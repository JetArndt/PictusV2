#include "../fileops.h"
#include "../file_reader.h"

#include <filesystem>
#include <mutex>
#include <gio/gio.h>
#include <wx/msgdlg.h>

namespace IO {
	using std::mutex;

	mutex g_mutexSHFileOperation;

	bool FileDelete(const std::string& file, wxWindow*) {
		std::error_code ec;
		return std::filesystem::remove(std::filesystem::u8path(file), ec) && !ec;
	}

	bool FileRecycle(const std::string& file, wxWindow* parent) {
		auto gf = g_file_new_for_path(file.c_str());
		GError* err = nullptr;
		auto ok = g_file_trash(gf, nullptr, &err);
		if(!ok && err != nullptr)
		{
			wxMessageBox(wxString::FromUTF8(err->message), L"Recycle Error", wxOK, parent);
		}
		if (err != nullptr) {
			g_error_free(err);
		}
		g_object_unref(gf);
		return ok;
	}

	std::string Rename(const std::string& old_name, const std::string& new_name, wxWindow*)
	{
		std::error_code ec;
		std::filesystem::rename(std::filesystem::u8path(old_name), std::filesystem::u8path(new_name), ec);
		if (ec) {
			return "";
		}
		return new_name;
	}

	bool SupportRecycle() {
		return true;
	}

	std::string GetPath(const std::string& s)
	{
		auto parent = std::filesystem::u8path(s).make_preferred().parent_path().u8string();
		if (parent.empty()) {
			return {};
		}
		if (parent.back() != '/') {
			parent += '/';
		}
		return parent;
	}
}
