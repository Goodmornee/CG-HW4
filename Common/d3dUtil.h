#pragma once

#include <Windows.h>
#include <wrl.h>
#include <dxgi1_4.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <string>
#include "d3dx12.h"

using Microsoft::WRL::ComPtr;

inline void ThrowIfFailed(HRESULT hr)
{
    if (FAILED(hr))
        throw hr;
}

class d3dUtil
{
public:
    static UINT CalcConstantBufferByteSize(UINT byteSize)
    {
        return (byteSize + 255) & ~255;
    }

    static ComPtr<ID3D12Resource> CreateDefaultBuffer(
        ID3D12Device* device, ID3D12GraphicsCommandList* cmdList,
        const void* initData, UINT64 byteSize, ComPtr<ID3D12Resource>& uploadBuffer);

    static ComPtr<ID3DBlob> CompileShader(
        const std::wstring& filename, const D3D_SHADER_MACRO* defines,
        const std::string& entrypoint, const std::string& target);
};
