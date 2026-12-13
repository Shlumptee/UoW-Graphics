#pragma once
#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.h"
#include "Core.h"

#include <iostream>

class Texture
{
public:
	ID3D12Resource* tex;
	int heapOffset;
	DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM;

	void Init(Core* core, int width, int height, int channels, unsigned char* data)
	{
		// Create texture in GPU heap
		D3D12_HEAP_PROPERTIES heapDesc;
		memset(&heapDesc, 0, sizeof(D3D12_HEAP_PROPERTIES));
		heapDesc.Type = D3D12_HEAP_TYPE_DEFAULT;

		// Texture descriptor
		D3D12_RESOURCE_DESC textureDesc;
		memset(&textureDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		textureDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		textureDesc.Width = width;
		textureDesc.Height = height;
		textureDesc.DepthOrArraySize = 1;
		textureDesc.MipLevels = 1;
		textureDesc.Format = format;
		textureDesc.SampleDesc.Count = 1;
		textureDesc.SampleDesc.Quality = 0;
		textureDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		textureDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

		// Create texture in COPY_DEST so GPU can upload pixels
		core->device->CreateCommittedResource(&heapDesc, D3D12_HEAP_FLAG_NONE, &textureDesc, D3D12_RESOURCE_STATE_COPY_DEST, NULL, IID_PPV_ARGS(&tex));

		// Get layout for upload
		D3D12_RESOURCE_DESC desc = tex->GetDesc();
		unsigned long long size;
		D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint;

		// Upload data to a shader-readable state
		core->device->GetCopyableFootprints(&desc, 0, 1, 0, &footprint, NULL, NULL, &size);
		unsigned int alignedWidth = ((width * channels) + 255) & ~255;
		core->uploadResource(tex, data, alignedWidth * height, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, &footprint);

		// SRV descriptor so shaders can access texture
		D3D12_CPU_DESCRIPTOR_HANDLE srvHandle = core->srvHeap.getNextCPUHandle();
		D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
		srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		srvDesc.Format = format;
		srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = 1;
		core->device->CreateShaderResourceView(tex, &srvDesc, srvHandle);
		heapOffset = core->srvHeap.used - 1;
	}

	void Load(Core* core,std::string filename)
	{
		int width = 0;
		int height = 0;
		int channels = 0;

		// Load image into texels using STB_Image
		unsigned char* texels = stbi_load(filename.c_str(), &width, &height, &channels, 0);
		// Convert to RGBA if only 3 channels
		if (channels == 3)
		{
			channels = 4;
			unsigned char* texelsWithAlpha = new unsigned char[width * height * channels];
			for (int i = 0; i < (width * height); i++)
			{
				texelsWithAlpha[i * 4] = texels[i * 3];
				texelsWithAlpha[(i * 4) + 1] = texels[(i * 3) + 1];
				texelsWithAlpha[(i * 4) + 2] = texels[(i * 3) + 2];
				texelsWithAlpha[(i * 4) + 3] = 255;
			}
			// Initialize texture using width, height, channels, and texelsWithAlpha
			Init(core, width, height, 4, texelsWithAlpha);
			delete[] texelsWithAlpha;
		}
		else
		{
			// Initialize texture using width, height, channels, and texels
			Init(core, width, height, channels, texels);
		}
		stbi_image_free(texels);
	}
};

class TextureManager
{
public:
	std::unordered_map<std::string, Texture*> textures;

	void Load(Core* core, const std::string& filename)
	{
		// Check if texture is already in the map
		if (textures.find(filename) != textures.end())
		{
			// Texture already loaded
			return;
		}

		// Create and load a new texture, then insert into map
		Texture* texture = new Texture();
		texture->Load(core, filename);
		textures.insert({ filename, texture });
	}

	int Find(const std::string& filename)
	{
		// Search through the map to find the requested texture
		if (textures.find(filename) != textures.end())
		{
			return textures.find(filename)->second->heapOffset;
		}
		// Texture not found
		return -1;
	}
};