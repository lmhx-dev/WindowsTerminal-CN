// Copyright (c) Microsoft Corporation.
// Licensed under the MIT license.

#include "pch.h"
#include "AzureConnection.h"
#include "AzureConnection.g.cpp"

using namespace winrt::Windows::Foundation;
using namespace winrt::Microsoft::Terminal::TerminalConnection;

namespace winrt::Microsoft::Terminal::TerminalConnection::implementation
{
    // {a1e3b0c0-5b0e-4f7d-9b7c-2b4f6a9e1c10} - arbitrary but stable
    winrt::guid AzureConnection::ConnectionType() noexcept
    {
        return { 0xa1e3b0c0, 0x5b0e, 0x4f7d, { 0x9b, 0x7c, 0x2b, 0x4f, 0x6a, 0x9e, 0x1c, 0x10 } };
    }

    bool AzureConnection::IsAzureConnectionAvailable() noexcept
    {
        // Azure Cloud Shell support was removed from this build because its
        // dependencies (cpprestsdk + boost + websocketpp) could not be built.
        return false;
    }

    void AzureConnection::Initialize(const Windows::Foundation::Collections::ValueSet& /*settings*/)
    {
    }

    void AzureConnection::Start()
    {
        // Report a permanent failure so the caller doesn't wait on us.
        _transitionToState(ConnectionState::Failed);
    }

    void AzureConnection::WriteInput(hstring const& /*data*/)
    {
    }

    void AzureConnection::Resize(uint32_t /*rows*/, uint32_t /*columns*/)
    {
    }

    void AzureConnection::Close()
    {
        _transitionToState(ConnectionState::Closed);
    }
}
