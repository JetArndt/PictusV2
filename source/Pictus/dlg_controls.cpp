#include "registry.h"
#include "dlg_controls.h"
#include "wintypes.h"
#include <wx/statbox.h>
#include <wx/stattext.h>
#include "settings_layout.h"

namespace App
{
	using namespace Intl;

	std::string App::SetControls::Caption()
	{
		return Intl::GetString(SIDSettingsControls);
	}

	class MouseActionClientData:public wxClientData
	{
	public:
		MouseAction Action;

		MouseActionClientData(MouseAction action):Action(action) {}
	};

	namespace {
		const std::vector<std::pair<StringID, MouseAction>> ClickActions = {
			{ SIDActionDisable, MouseDisable },
			{ SIDActionPan, MousePan },
			{ SIDActionContextMenu, MouseContext },
			{ SIDActionToggleFullSizeDefaultZoom, MouseToggleFullSizeDefaultZoom },
			{ SIDActionFullscreen, MouseFullscreen },
			{ SIDActionNextImage, MouseNextImage },
			{ SIDActionPreviousImage, MousePrevImage },
			{ SIDActionZoomIn, MouseZoomIn },
			{ SIDActionZoomOut, MouseZoomOut },
			{ SIDActionRotateLeft, MouseRotateLeft },
			{ SIDActionRotateRight, MouseRotateRight }
		};

		const std::vector<std::pair<StringID, MouseAction>> DoubleClickActions = {
			{ SIDActionDisable, MouseDisable },
			{ SIDActionContextMenu, MouseContext },
			{ SIDActionToggleFullSizeDefaultZoom, MouseToggleFullSizeDefaultZoom },
			{ SIDActionFullscreen, MouseFullscreen },
			{ SIDActionNextImage, MouseNextImage },
			{ SIDActionPreviousImage, MousePrevImage },
			{ SIDActionZoomIn, MouseZoomIn },
			{ SIDActionZoomOut, MouseZoomOut },
			{ SIDActionRotateLeft, MouseRotateLeft },
			{ SIDActionRotateRight, MouseRotateRight }
		};

		const std::vector<std::pair<StringID, MouseAction>> WheelActions = {
			{ SIDActionDisable, MouseDisable },
			{ SIDActionNextImage, MouseNextImage },
			{ SIDActionPreviousImage, MousePrevImage },
			{ SIDActionZoomIn, MouseZoomIn },
			{ SIDActionZoomOut, MouseZoomOut },
			{ SIDActionRotateLeft, MouseRotateLeft },
			{ SIDActionRotateRight, MouseRotateRight }
		};
	}

	SetControls::SetControls(wxWindow *parent) :
		App::SettingsPage{parent},
		m_cbLeftMouse{nullptr},
		m_cbMiddleMouse{nullptr},
		m_cbRightMouse{nullptr},
		m_cbExtra1Mouse{nullptr},
		m_cbExtra2Mouse{nullptr},
		m_cbLeftMouseDoubleClick{nullptr},
		m_cbMiddleMouseDoubleClick{nullptr},
		m_cbRightMouseDoubleClick{nullptr},
		m_cbExtra1MouseDoubleClick{nullptr},
		m_cbExtra2MouseDoubleClick{nullptr},
		m_cbWheelUp{nullptr},
		m_cbWheelDown{nullptr}
	{
		auto clickGroup = new wxStaticBoxSizer(wxVERTICAL, this, Win::GetStringWx(SIDSettingsControlsClick));
		m_cbLeftMouse = initMouseActionList(clickGroup, SIDSettingsControlsLeftMouse, ClickActions);
		m_cbMiddleMouse = initMouseActionList(clickGroup, SIDSettingsControlsMiddleMouse, ClickActions);
		m_cbRightMouse = initMouseActionList(clickGroup, SIDSettingsControlsRightMouse, ClickActions);
		m_cbExtra1Mouse = initMouseActionList(clickGroup, SIDSettingsControlsExtra1Mouse, ClickActions);
		m_cbExtra2Mouse = initMouseActionList(clickGroup, SIDSettingsControlsExtra2Mouse, ClickActions);

		auto dblClickGroup = new wxStaticBoxSizer(wxVERTICAL, this, Win::GetStringWx(SIDSettingsControlsDoubleClick));
		m_cbLeftMouseDoubleClick = initMouseActionList(dblClickGroup, SIDSettingsControlsLeftMouse, DoubleClickActions);
		m_cbMiddleMouseDoubleClick = initMouseActionList(dblClickGroup, SIDSettingsControlsMiddleMouse, DoubleClickActions);
		m_cbRightMouseDoubleClick = initMouseActionList(dblClickGroup, SIDSettingsControlsRightMouse, DoubleClickActions);
		m_cbExtra1MouseDoubleClick = initMouseActionList(dblClickGroup, SIDSettingsControlsExtra1Mouse, DoubleClickActions);
		m_cbExtra2MouseDoubleClick = initMouseActionList(dblClickGroup, SIDSettingsControlsExtra2Mouse, DoubleClickActions);

		auto mouseWheelGroup = new wxStaticBoxSizer(wxVERTICAL, this, Win::GetStringWx(SIDSettingsControlsScrollWheel));
		m_cbWheelUp = initMouseActionList(mouseWheelGroup, SIDSettingsControlsWheelUp, WheelActions);
		m_cbWheelDown = initMouseActionList(mouseWheelGroup, SIDSettingsControlsWheelDown, WheelActions);

		auto topSizer = new wxBoxSizer(wxVERTICAL);
		topSizer->Add(clickGroup, StaticBoxOuterPadding(0));
		topSizer->Add(dblClickGroup, StaticBoxOuterPadding(0));
		topSizer->Add(mouseWheelGroup, StaticBoxOuterPadding(0));

		SetSizerAndFit(topSizer);
	}

	void SetControls::PerformUpdateFromSettings(const Reg::Settings &settings)
	{
		SetComboAction(m_cbLeftMouse, settings.Mouse.OnMouseLeft);
		SetComboAction(m_cbMiddleMouse, settings.Mouse.OnMouseMiddle);
		SetComboAction(m_cbRightMouse, settings.Mouse.OnMouseRight);
		SetComboAction(m_cbExtra1Mouse, settings.Mouse.OnMouseExtra1);
		SetComboAction(m_cbExtra2Mouse, settings.Mouse.OnMouseExtra2);

		SetComboAction(m_cbLeftMouseDoubleClick, settings.Mouse.OnMouseLeftDbl);
		SetComboAction(m_cbMiddleMouseDoubleClick, settings.Mouse.OnMouseMiddleDbl);
		SetComboAction(m_cbRightMouseDoubleClick, settings.Mouse.OnMouseRightDbl);
		SetComboAction(m_cbExtra1MouseDoubleClick, settings.Mouse.OnMouseExtra1Dbl);
		SetComboAction(m_cbExtra2MouseDoubleClick, settings.Mouse.OnMouseExtra2Dbl);

		SetComboAction(m_cbWheelUp, settings.Mouse.OnMouseWheelUp);
		SetComboAction(m_cbWheelDown, settings.Mouse.OnMouseWheelDown);
	}


	void SetControls::onWriteSettings(Reg::Settings &settings)
	{
		settings.Mouse.OnMouseLeft = GetComboAction(m_cbLeftMouse);
		settings.Mouse.OnMouseMiddle = GetComboAction(m_cbMiddleMouse);
		settings.Mouse.OnMouseRight = GetComboAction(m_cbRightMouse);
		settings.Mouse.OnMouseExtra1 = GetComboAction(m_cbExtra1Mouse);
		settings.Mouse.OnMouseExtra2 = GetComboAction(m_cbExtra2Mouse);

		settings.Mouse.OnMouseLeftDbl = GetComboAction(m_cbLeftMouseDoubleClick);
		settings.Mouse.OnMouseMiddleDbl = GetComboAction(m_cbMiddleMouseDoubleClick);
		settings.Mouse.OnMouseRightDbl = GetComboAction(m_cbRightMouseDoubleClick);
		settings.Mouse.OnMouseExtra1Dbl = GetComboAction(m_cbExtra1MouseDoubleClick);
		settings.Mouse.OnMouseExtra2Dbl = GetComboAction(m_cbExtra2MouseDoubleClick);

		settings.Mouse.OnMouseWheelUp = GetComboAction(m_cbWheelUp);
		settings.Mouse.OnMouseWheelDown = GetComboAction(m_cbWheelDown);
	}

	App::MouseAction SetControls::GetComboAction(wxChoice *cb)
	{
		auto clientData = dynamic_cast<MouseActionClientData*>(cb->GetClientObject(cb->GetSelection()));
		if (clientData == nullptr)
		{
			throw EXCEPTION(Err::CriticalError, "Client data had wrong type");
		}
		return clientData->Action;
	}

	void SetControls::SetComboAction(wxChoice *cb, App::MouseAction action)
	{
		for(unsigned i=0; i < cb->GetCount(); i++)
		{
			auto clientData = dynamic_cast<MouseActionClientData*>(cb->GetClientObject(i));
			if (clientData == nullptr)
			{
				throw EXCEPTION(Err::CriticalError, "Client data had wrong type");
			}
			if(clientData->Action == action)
			{
				cb->SetSelection(i);
				return;
			}
		}
	}

	wxChoice* SetControls::initMouseActionList(wxStaticBoxSizer* parent, StringID label, const std::vector<std::pair<StringID, MouseAction>>& actions)
	{
		auto ctrl = new wxChoice(parent->GetStaticBox(), wxID_ANY);
		for (const auto& item : actions)
		{
			ctrl->Append(Win::GetStringWx(item.first), new MouseActionClientData(item.second));
		}

		auto row = new wxBoxSizer(wxHORIZONTAL);
		row->Add(ctrl, wxSizerFlags(0).Border(wxRIGHT, GetPadding()));
		row->Add(new wxStaticText(parent->GetStaticBox(), wxID_ANY, Win::GetStringWx(label)), wxSizerFlags(0));

		parent->Add(row, StaticBoxInnerPadding(0));
		return ctrl;
	}
}
