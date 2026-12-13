#pragma once

#include "WallpaperEngine/Data/Model/Types.h"
#include "include/cef_client.h"

namespace WallpaperEngine::WebBrowser::CEF {
// *************************************************************************
//! \brief Provide access to browser-instance-specific callbacks. A single
//! CefClient instance can be shared among any number of browsers.
// *************************************************************************
class BrowserClient : public CefClient, public CefLoadHandler {
public:
    BrowserClient (
	CefRefPtr<CefRenderHandler> renderHandler, std::string projectOrigin, const Data::Model::Properties& properties
    );

    [[nodiscard]] CefRefPtr<CefRenderHandler> GetRenderHandler () override;
    [[nodiscard]] CefRefPtr<CefLoadHandler> GetLoadHandler () override;
    void OnLoadEnd (CefRefPtr<CefBrowser> browser, CefRefPtr<CefFrame> frame, int httpStatusCode) override;

private:
    CefRefPtr<CefRenderHandler> m_renderHandler = nullptr;
    std::string m_projectOrigin;
    std::string m_userPropertiesScript;

    IMPLEMENT_REFCOUNTING (BrowserClient);
};
} // namespace WallpaperEngine::WebBrowser::CEF
