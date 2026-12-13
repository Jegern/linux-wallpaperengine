#include "BrowserClient.h"
#include "WallpaperEngine/Data/Model/Property.h"
#include "WallpaperEngine/Data/Model/UserSetting.h"

#include <nlohmann/json.hpp>

using namespace WallpaperEngine::WebBrowser::CEF;
using WallpaperEngine::Data::Model::DynamicValue;
using nlohmann::json;

BrowserClient::BrowserClient (
    CefRefPtr<CefRenderHandler> renderHandler, std::string projectOrigin, const Data::Model::Properties& properties
) : m_renderHandler (std::move (renderHandler)), m_projectOrigin (std::move (projectOrigin)) {
    auto values = json::object ();
    for (const auto& [name, property] : properties) {
	json value;
	switch (property->getType ()) {
	    case DynamicValue::Boolean:
		value = property->getBool ();
		break;
	    case DynamicValue::Float:
		value = property->getFloat ();
		break;
	    case DynamicValue::Int:
		value = property->getInt ();
		break;
	    case DynamicValue::String:
		value = property->getString ();
		break;
	    case DynamicValue::Vec4: {
		const auto& color = property->getVec3 ();
		value = std::to_string (color.r) + " " + std::to_string (color.g) + " " + std::to_string (color.b);
		break;
	    }
	    default:
		continue;
	}
	values[name] = { { "value", std::move (value) } };
    }

    if (!values.empty ()) {
	const auto data = json (values.dump (-1, ' ', true, json::error_handler_t::replace)).dump ();
	m_userPropertiesScript = "(() => { const listener = window.wallpaperPropertyListener; "
	    "if (typeof listener?.applyUserProperties === 'function') listener.applyUserProperties(JSON.parse("
	    + data + ")); })();";
    }
}

CefRefPtr<CefRenderHandler> BrowserClient::GetRenderHandler () { return m_renderHandler; }

CefRefPtr<CefLoadHandler> BrowserClient::GetLoadHandler () { return this; }

void BrowserClient::OnLoadEnd (CefRefPtr<CefBrowser>, CefRefPtr<CefFrame> frame, int) {
    if (m_userPropertiesScript.empty () || !frame->IsMain ()) {
	return;
    }

    const auto url = frame->GetURL ();
    if (url.ToString ().starts_with (m_projectOrigin)) {
	frame->ExecuteJavaScript (m_userPropertiesScript, url, 1);
    }
}
