#ifndef PICTUS_WINDOW_COMPOSITION_H
#define PICTUS_WINDOW_COMPOSITION_H

#include "appreg.h"

class wxWindow;

namespace Win {
	class WindowComposition {
	public:
		WindowComposition();
		~WindowComposition();

		WindowComposition(const WindowComposition&) = delete;
		WindowComposition& operator=(const WindowComposition&) = delete;

		void Apply(wxWindow* window, const Reg::RenderSettings& settings);

	private:
		void* m_window = nullptr;
		Reg::BackgroundMode m_mode = Reg::BackgroundMode::Solid;
	};
}

#endif
