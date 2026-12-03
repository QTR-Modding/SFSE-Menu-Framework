#pragma once

#include <Windows.h>
#include <d3d12.h>
#include <wrl/client.h>

namespace SFSEMenuFramework::D3D12Interfaces
{
	inline constexpr GUID streamlineNativeInterface{
		0xADEC44E2, 0x61F0, 0x45C3,
		{ 0xAD, 0x9F, 0x1B, 0x37, 0x37, 0x92, 0x84, 0xFF }
	};
	inline constexpr GUID reshadeNativeInterface{
		0x7F2C9A11, 0x3B4E, 0x4D6A,
		{ 0x81, 0x2F, 0x5E, 0x9C, 0xD3, 0x7A, 0x1B, 0x42 }
	};

	[[nodiscard]] bool HasSameIdentity(IUnknown* a_left, IUnknown* a_right) noexcept;
	[[nodiscard]] Microsoft::WRL::ComPtr<IUnknown> ResolveNative(IUnknown* a_object) noexcept;
	[[nodiscard]] Microsoft::WRL::ComPtr<ID3D12Device> GetNativeDevice(ID3D12DeviceChild* a_child) noexcept;
}
