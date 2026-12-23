#ifndef PICTUS_THEME_H
#define PICTUS_THEME_H

class wxWindow;

namespace Win {
	void ApplyAppTheme(bool dark);
	bool IsDarkMode();
	void ApplyTheme(wxWindow* window);
	void TrimWorkingSet();
}

#endif
