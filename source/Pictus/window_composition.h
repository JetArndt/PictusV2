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
		void UpdateBounds();
		void SetVisible(bool visible);

	private:
		void DestroyBackdrop();
		void EnsureBackdrop();
		void UpdateBackdrop();

		void* m_window = nullptr;
		void* m_backdrop = nullptr;
		Reg::BackgroundMode m_mode = Reg::BackgroundMode::Solid;
		Img::Color m_tint;
		bool m_visible = false;
		int m_lastX = 0;
		int m_lastY = 0;
		int m_lastWidth = 0;
		int m_lastHeight = 0;
	};
}

#endif
