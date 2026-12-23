#include "GliDX6vf/GliDX6vf.h"
#include "GliDX6vf/GliDX6vf_State.h"
#include "GliDX6vf/GLI_DX6Types.h"

#define GLI_DDPF_ALPHAPIXELS 0x00000001u
#define GLI_DDPF_PALETTEINDEXED8 0x00000020u
#define GLI_DDPF_RGB 0x00000040u

#define M_ulTextureCaps (((DWORD *)GLI_g_GliCaps)[2])

#define M_Select(place)       GLI_g_SelectedTextureFormats[place] = (unsigned char)i
#define M_SelectIfFree(place) if (GLI_g_SelectedTextureFormats[place] == 0xff) M_Select(place)
#define M_Is1555(format)      ((format)->dwRGBAlphaBitMask == 1 || (format)->dwRGBAlphaBitMask == 0x8000)

static HRESULT CALLBACK GLI_EnumTextureFormatsCallback(void *pixelFormat, void *context)
{
    (void)context;

    if ((((GLI_DDPIXELFORMAT *)pixelFormat)->dwFlags & 0x000e0000u) != 0) {
        return 1;
    }

#ifdef GLI_DX6_FIXES
    if (GLI_g_TextureFormatCount < GLI_TEXTURE_FORMAT_RECORD_COUNT)
#endif
    {
        memset(GLI_g_TextureFormats[GLI_g_TextureFormatCount], 0, GLI_TEXTURE_FORMAT_RECORD_SIZE);
        memcpy(GLI_g_TextureFormats[GLI_g_TextureFormatCount], pixelFormat, GLI_TEXTURE_FORMAT_RECORD_SIZE);
    }
    GLI_g_TextureFormatCount++;
    return 1;
}

int __cdecl GLI_EnumTextureFormats(void)
{
    HRESULT result;
    long lCount;
    long i;
    GLI_DDPIXELFORMAT *pFormat;

    GLI_g_TextureFormatCount = 0;
    result = GLI_g_pDirect3DDevice3->lpVtbl->EnumTextureFormats(
        GLI_g_pDirect3DDevice3, GLI_EnumTextureFormatsCallback, NULL);
    if (result != 0) {
        return result;
    }

    memset(GLI_g_SelectedTextureFormats, 0xff, GLI_TEXTURE_FORMAT_SELECTED_COUNT);

    lCount = (long)GLI_g_TextureFormatCount;
#ifdef GLI_DX6_FIXES
    if (lCount > GLI_TEXTURE_FORMAT_RECORD_COUNT)
        lCount = GLI_TEXTURE_FORMAT_RECORD_COUNT;
#endif
    for (i = 0; i < lCount; i++)
    {
        pFormat = (GLI_DDPIXELFORMAT *)GLI_g_TextureFormats[i];
        if (pFormat->dwFlags & GLI_DDPF_RGB)
        {
            if (pFormat->dwRGBBitCount == 32)
            {
                if (pFormat->dwFlags & GLI_DDPF_ALPHAPIXELS)
                    M_Select(5);
                else
                    M_Select(4);
            }
            else if (pFormat->dwRGBBitCount == 16)
            {
                if (pFormat->dwFlags & GLI_DDPF_ALPHAPIXELS)
                {
                    if (pFormat->dwRGBAlphaBitMask == 0xf000 || pFormat->dwRGBAlphaBitMask == 0xf)
                        M_Select(0);
                    else if (!M_Is1555(pFormat))
                    {
                        M_SelectIfFree(0);
                    }
                    else if (M_Is1555(pFormat))
                        M_Select(1);
                    else
                    {

                        M_SelectIfFree(0);
                        M_SelectIfFree(1);
                    }
                }
                else
                {
                    if (pFormat->dwGBitMask == 0x7e0)
                    {
                        M_Select(2);
                        M_SelectIfFree(0);
                        M_SelectIfFree(1);
                    }
                    else if (pFormat->dwGBitMask == 0x3e0)
                    {

                        if (GLI_g_SelectedTextureFormats[2] != 0xff)
                            M_Select(2);
                        M_SelectIfFree(0);
                        M_SelectIfFree(1);
                    }
                }
            }
            else if (pFormat->dwRGBBitCount == 8)
            {
                if (pFormat->dwFlags & GLI_DDPF_PALETTEINDEXED8)
                    M_Select(3);
            }
        }
    }

    if (GLI_g_SelectedTextureFormats[3] == 0xff && (M_ulTextureCaps & 1))
        M_ulTextureCaps -= 1;

    return 0;
}
