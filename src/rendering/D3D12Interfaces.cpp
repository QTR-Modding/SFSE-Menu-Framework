#include "rendering/D3D12Interfaces.h"

#include <utility>

using Microsoft::WRL::ComPtr;

bool SFSEMenuFramework::D3D12Interfaces::HasSameIdentity(IUnknown* a_left, IUnknown* a_right) noexcept
{
	if (!a_left || !a_right) {
		return false;
	}

	ComPtr<IUnknown> leftIdentity;
	ComPtr<IUnknown> rightIdentity;
	return SUCCEEDED(a_left->QueryInterface(IID_PPV_ARGS(leftIdentity.GetAddressOf()))) &&
	       SUCCEEDED(a_right->QueryInterface(IID_PPV_ARGS(rightIdentity.GetAddressOf()))) &&
	       leftIdentity && leftIdentity.Get() == rightIdentity.Get();
}

ComPtr<IUnknown> SFSEMenuFramework::D3D12Interfaces::ResolveNative(IUnknown* a_object) noexcept
{
	constexpr unsigned maxProxyDepth = 8;
	ComPtr<IUnknown> object = a_object;
	for (unsigned depth = 0; object && depth < maxProxyDepth; ++depth) {
		ComPtr<IUnknown> next;
		auto result = object->QueryInterface(
			streamlineNativeInterface, reinterpret_cast<void**>(next.GetAddressOf()));
		if (result == E_NOINTERFACE) {
			result = object->QueryInterface(
				reshadeNativeInterface, reinterpret_cast<void**>(next.ReleaseAndGetAddressOf()));
		}
		if (result == E_NOINTERFACE) {
			return object;
		}
		if (FAILED(result) || !next || next.Get() == object.Get()) {
			return {};
		}
		object = std::move(next);
	}
	return {};
}

ComPtr<ID3D12Device> SFSEMenuFramework::D3D12Interfaces::GetNativeDevice(ID3D12DeviceChild* a_child) noexcept
{
	ComPtr<ID3D12Device> device;
	if (!a_child || FAILED(a_child->GetDevice(IID_PPV_ARGS(device.GetAddressOf()))) || !device) {
		return {};
	}
	const auto native = ResolveNative(device.Get());
	if (native.Get() == device.Get()) {
		return device;
	}
	if (!native || FAILED(native.As(&device))) {
		return {};
	}
	return device;
}
