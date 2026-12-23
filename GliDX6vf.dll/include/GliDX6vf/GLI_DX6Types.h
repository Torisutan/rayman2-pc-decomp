#pragma once

typedef struct GLI_DDPIXELFORMAT_
{
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwFourCC;
    DWORD dwRGBBitCount;
    DWORD dwRBitMask;
    DWORD dwGBitMask;
    DWORD dwBBitMask;
    DWORD dwRGBAlphaBitMask;
} GLI_DDPIXELFORMAT;

typedef struct GLI_DDCOLORKEY_
{
    DWORD dwColorSpaceLowValue;
    DWORD dwColorSpaceHighValue;
} GLI_DDCOLORKEY;

typedef struct GLI_DDSURFACEDESC2_
{
    DWORD             dwSize;
    DWORD             dwFlags;
    DWORD             dwHeight;
    DWORD             dwWidth;
    LONG              lPitch;
    DWORD             dwBackBufferCount;
    DWORD             dwMipMapCount;
    DWORD             dwAlphaBitDepth;
    DWORD             dwReserved;
    void             *lpSurface;
    GLI_DDCOLORKEY    ddckCKDestOverlay;
    GLI_DDCOLORKEY    ddckCKDestBlt;
    GLI_DDCOLORKEY    ddckCKSrcOverlay;
    GLI_DDCOLORKEY    ddckCKSrcBlt;
    GLI_DDPIXELFORMAT ddpfPixelFormat;
    DWORD             ddsCaps[4];
    DWORD             dwTextureStage;
} GLI_DDSURFACEDESC2;
