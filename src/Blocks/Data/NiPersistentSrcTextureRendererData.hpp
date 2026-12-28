#pragma once
#include "Core/NiHeader.hpp"
#include "Core/NiVersion.hpp"
#include "Reader.hpp"
#include "Types/MipMap.hpp"
#include "Blocks/NiPalette.hpp"
#include "Blocks/NiPixelFormat.hpp"
#include "Types/Ref.hpp"
#include <cstdint>
#include <vector>

enum class NIFORGE_API PlatformID : uint32_t
{
	PLT_ANY = 0,
	PLT_XENON = 1,
	PLT_PS3 = 2,
	PLT_DX9 = 3,
	PLT_WII = 4,
	PLT_D3D10 = 5
};

enum class NIFORGE_API RendererID : uint32_t
{
	RENDERER_XBOX360 = 0,
	RENDERER_PS3 = 1,
	RENDERER_DX9 = 2,
	RENDERER_D3D10 = 3,
	RENDERER_WII = 4,
	RENDERER_GENERIC = 5,
	RENDERER_D3D11 = 6
};

struct NIFORGE_API NiPersistentSrcTextureRendererData : NiPixelFormat
{
public:
	Ref<NiPalette> palette;
	uint32_t numMipMaps;
	uint32_t bytesPerPixel;
	std::vector<MipMap> mipMaps;
	uint32_t numPixels;
	uint32_t padNumPixels;
	uint32_t numFaces;
	uint32_t platformOrRenderer; // PlatformID (< 30.1.0.0) or RendererID (>= 30.1.0.0)
	std::vector<uint8_t> pixelData;

	NiPersistentSrcTextureRendererData(Reader& reader, const NiHeader& header)
		: NiPixelFormat(reader, header), palette(Ref<NiPalette>(reader)) {
		numMipMaps = reader.read<uint32_t>();
		bytesPerPixel = reader.read<uint32_t>();
		mipMaps.reserve(numMipMaps);

		for (uint32_t i = 0; i < numMipMaps; i++) {
			mipMaps.push_back(reader.read<MipMap>());
		}

		numPixels = reader.read<uint32_t>();
		padNumPixels = reader.read<uint32_t>();
		numFaces = reader.read<uint32_t>();
		platformOrRenderer = reader.read<uint32_t>();

		uint32_t faceCount = (numFaces > 0) ? numFaces : 1;
		uint32_t pixelBytes = (padNumPixels > 0) ? padNumPixels : numPixels;
		pixelData = reader.read(static_cast<size_t>(pixelBytes) * faceCount);
	}
};
