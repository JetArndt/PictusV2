#include <wx/sizer.h>
#include <wx/statbox.h>
#include <wx/stattext.h>
#include <wx/msgdlg.h>
#include "dlg_interface.h"
#include "registry.h"
#include "wintypes.h"
#include "settings_layout.h"
#include "fileassociations.h"

namespace App
{
	bool SetInterface::IsRootPage() const
	{
		return false;
	}

	std::string SetInterface::Caption()
	{
		return Intl::GetString(SIDSettingsInterface);
	}

	SetInterface::SetInterface(wxWindow *parent) :
		App::SettingsPage{parent},
		m_showStatusBar{nullptr},
		m_alwaysOnTop{nullptr},
		m_darkMode{nullptr},
		m_blackBackground{nullptr},
		m_setDefaultPhotoApp{nullptr}
	{
		auto topSizer = new wxBoxSizer(wxVERTICAL);
		auto statusBox = new wxStaticBoxSizer(wxHORIZONTAL, this, Win::GetStringWx(SIDSettingsInterfaceStatusBar));
		m_showStatusBar = new wxCheckBox(statusBox->GetStaticBox(), wxID_ANY, Win::GetStringWx(SIDSettingsInterfaceShowStatusBar));
		statusBox->Add(m_showStatusBar, StaticBoxInnerPadding(0));
		m_alwaysOnTop = new wxCheckBox(this, wxID_ANY, Win::GetStringWx(SIDSettingsInterfaceAlwaysOnTop));
		m_darkMode = new wxCheckBox(this, wxID_ANY, Win::GetStringWx(SIDSettingsInterfaceDarkMode));
		m_blackBackground = new wxCheckBox(this, wxID_ANY, Win::GetStringWx(SIDSettingsInterfaceBlackBackground));

		topSizer->Add(statusBox, StaticBoxOuterPadding(0));
		topSizer->Add(m_alwaysOnTop, wxSizerFlags(0).Expand());
		topSizer->Add(m_darkMode, wxSizerFlags(0).Expand());
		topSizer->Add(m_blackBackground, wxSizerFlags(0).Expand());

#ifdef _WIN32
		auto defaultAppsBox = new wxStaticBoxSizer(
			wxVERTICAL,
			this,
			Win::GetStringWx(SIDSettingsInterfaceDefaultPhotoApp));
		auto description = new wxStaticText(
			defaultAppsBox->GetStaticBox(),
			wxID_ANY,
			Win::GetStringWx(SIDSettingsInterfaceDefaultPhotoAppDescription));
		description->Wrap(460);
		m_setDefaultPhotoApp = new wxButton(
			defaultAppsBox->GetStaticBox(),
			wxID_ANY,
			Win::GetStringWx(SIDSettingsInterfaceSetDefaultPhotoApp));
		m_setDefaultPhotoApp->Bind(wxEVT_BUTTON, [](wxCommandEvent&) {
			App::RegisterPictusV2AsPhotoApp();
			if (!App::OpenDefaultAppsSettings())
			{
				wxMessageBox(
					Win::GetStringWx(SIDSettingsInterfaceDefaultAppsOpenFailed),
					L"Pictus V2",
					wxOK | wxICON_INFORMATION);
			}
		});
		defaultAppsBox->Add(description, wxSizerFlags(0).Expand().Border(wxALL, 5));
		defaultAppsBox->Add(m_setDefaultPhotoApp, wxSizerFlags(0).Border(wxALL, 5));
		topSizer->Add(defaultAppsBox, StaticBoxOuterPadding(0));
#endif

		SetSizerAndFit(topSizer);
	}

	void SetInterface::PerformUpdateFromSettings(const Reg::Settings &settings)
	{
		m_showStatusBar->SetValue(settings.View.ShowStatusBar);
		m_alwaysOnTop->SetValue(settings.View.AlwaysOnTop);
		m_darkMode->SetValue(settings.View.DarkMode);
		m_blackBackground->SetValue(settings.Render.BlackBackground);
	}

	void SetInterface::onWriteSettings(Reg::Settings &settings)
	{
		settings.View.ShowStatusBar = m_showStatusBar->GetValue();
		settings.View.AlwaysOnTop = m_alwaysOnTop->GetValue();
		settings.View.DarkMode = m_darkMode->GetValue();
		settings.Render.BlackBackground = m_blackBackground->GetValue();
	}
}
