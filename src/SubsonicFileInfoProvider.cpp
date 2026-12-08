#include "SubsonicFileInfoProvider.h"

#include "Diagnostics.h"
#include "PlaylistBridge.h"

SubsonicFileInfoProvider::SubsonicFileInfoProvider(IAIMPCore* core, SubsonicRepository* repository)
    : core_(core), repository_(repository) {
}

HRESULT WINAPI SubsonicFileInfoProvider::QueryInterface(REFIID riid, void** ppvObject) {
    if (!ppvObject) {
        return E_POINTER;
    }
    *ppvObject = nullptr;
    if (riid == IID_IUnknown || riid == IID_IAIMPExtensionFileInfoProvider) {
        *ppvObject = static_cast<IAIMPExtensionFileInfoProvider*>(this);
        AddRef();
        return S_OK;
    }
    return E_NOINTERFACE;
}

HRESULT WINAPI SubsonicFileInfoProvider::GetFileInfo(IAIMPString* FileURI, IAIMPFileInfo* Info) {
    if (!FileURI || !Info) {
        return E_POINTER;
    }

    const std::wstring uri = FromAimpString(FileURI);
    const std::wstring songId = PlaylistBridge::ExtractSubsonicSongId(uri);
    if (songId.empty()) {
        return E_FAIL;
    }

    const auto track = repository_ ? repository_->GetSong(songId) : std::nullopt;
    if (!track) {
        LogInfo(L"Subsonic file info provider: metadata not found. Id=" + songId);
        return E_FAIL;
    }

    return PlaylistBridge::SetFileInfo(core_.get(), Info, uri, *track);
}

void SubsonicFileInfoProvider::SetRepository(SubsonicRepository* repository) {
    repository_ = repository;
    LogInfo(L"Subsonic file info provider repository updated.");
}
