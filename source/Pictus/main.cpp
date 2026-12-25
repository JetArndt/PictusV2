#include "main.h"
#include "viewer.h"
#include "lang_val.h"
#include "registry.h"
#include "config.h"
//#include "control.h"
#include "orz/logger.h"
#include "ipc_client.h"
#include "ipc_server.h"
#include "theme.h"
#include "fileassociations.h"
#include <cstdio>
#include <exception>
#include <memory>

#include <wx/app.h>
#include <wx/msgdlg.h>
#include <wx/snglinst.h>

const wchar_t* ClassName = L"PictusV2MainMutex";

class MyApp:public wxApp
{
public:
	void OnUnhandledException() override
	{
		try {
			throw;
		}
		catch (const std::exception& e) {
			std::fprintf(stderr, "Unhandled exception: %s\n", e.what());
		}
		catch (...) {
			std::fprintf(stderr, "Unhandled non-standard exception\n");
		}
		std::fflush(stderr);
	}

	bool OnInit() override
	{
		SetVendorName("Poppeman");

		if(argc > 1)
		{
			// Workaround for bug or weird wxWidgets behavior.
			// "something.exe" "some long argument" results in the following:
			//    argv[0] = something.exe
			//    argv[1] = some long argument"
			std::string params(argv[1].ToUTF8());
			if (!params.empty() && params.back() == '"' && params.front() != '"') {
				params.pop_back();
			}

			if (handle_cli(params)) {
				return true;
			}
			return start_app(params) == EXIT_SUCCESS;
		}
		else
		{
			return start_app("") == EXIT_SUCCESS;
		}
	}

	int OnRun() override
	{
		if (m_cliHandled) {
			return m_cliExitCode;
		}
		return wxApp::OnRun();
	}

	MyApp():
		m_singleMutex(ClassName)
	{}

	~MyApp() {}

private:
	std::unique_ptr<App::Viewer> m_viewer;
	Img::CodecFactoryStore cfs;
	wxSingleInstanceChecker m_singleMutex;
	std::unique_ptr<IPC::OpenFileServer> m_server;
	bool m_cliHandled = false;
	int m_cliExitCode = EXIT_SUCCESS;

	bool handle_cli(const std::string& params) {
		if (params == "--register-defaults") {
			m_cliHandled = true;
			m_cliExitCode = App::RegisterPictusV2AsPhotoApp() ? EXIT_SUCCESS : EXIT_FAILURE;
			return true;
		}
		if (params == "--unregister-defaults") {
			m_cliHandled = true;
			App::UnregisterPictusV2AsPhotoApp();
			m_cliExitCode = EXIT_SUCCESS;
			return true;
		}
		if (params == "--open-default-settings") {
			m_cliHandled = true;
			m_cliExitCode = App::OpenDefaultAppsSettings() ? EXIT_SUCCESS : EXIT_FAILURE;
			return true;
		}
		return false;
	}

	int start_app(std::string params) {
		if (params == "--cleanup") {
			// If the user refused to uninstall the previous version when upgrading, the uninstaller will likely call pictus.exe with --cleanup
			// as parameter. Let's not throw up a blank Pictus V2 windows in that situation.
			// This applies when 1.1.4.0 or older was installed.
			return EXIT_SUCCESS;
		}

		try {
			cfs.AddBuiltinCodecs();

			auto cfg = Reg::Load(App::cg_SettingsLocation);
			Win::ApplyAppTheme(cfg.View.DarkMode);

			// TODO: Control logging by some other mechanism, such as an .ini setting
			//Log.SetOutput(assure_folder(App::cg_RunLogLocation));

			Intl::LanguageTable(c_lang_strings);
			Intl::CurrentLanguage(cfg.View.Language);

			m_viewer = std::make_unique<App::Viewer>(&cfs, cfg);
			m_viewer->CreateWindow();
			if (cfg.View.MultipleInstances == false && m_singleMutex.IsAnotherRunning())
			{
				IPC::SendOpenFile(ClassName, params);
				return EXIT_FAILURE;
			}

			m_server = std::make_unique<IPC::OpenFileServer>(m_viewer.get());
			m_server->Create(ClassName);

			// Attempt to display viewer
			if (m_viewer->Init(params.c_str()))
			{
				m_viewer->Show(true);
			}

			//viewer.StartApplication();
		}
		catch(Err::DuplicateInstance&) {
			// This is not something out of the ordinary.
		}
		catch(std::exception& e) {
			Log << "Exception caught:\n" << e.what() << "\n";
			wxMessageBox((L"An error occurred: " + UTF8ToWString(e.what())).c_str(), L"Pictus V2 Error", wxOK);
			//throw;	// Good for debugging
		}

		//Win::Control::DestructControls();

		return EXIT_SUCCESS;
	}

};

wxIMPLEMENT_APP(MyApp);
