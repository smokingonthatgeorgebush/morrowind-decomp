// The matrix functions of Direct3D's helper library (D3DX) that game code calls.
#ifndef GAME_D3DX_MATH_H
#define GAME_D3DX_MATH_H

struct D3DXVector2 {
    D3DXVector2() {}
    D3DXVector2(float fX, float fY) { x = fX; y = fY; }

    float x, y;
};

struct D3DXVector3 {
    D3DXVector3() {}
    D3DXVector3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    float x, y, z;
};

struct D3DXMatrix {
    D3DXMatrix() {}

    float m[4][4];
};

extern "C" {
D3DXMatrix* __stdcall D3DXMatrixMultiply(D3DXMatrix* pOut, const D3DXMatrix* pLeft, const D3DXMatrix* pRight);   // 0x00669140
D3DXMatrix* __stdcall D3DXMatrixTranspose(D3DXMatrix* pOut, const D3DXMatrix* pMatrix);                          // 0x00669389
D3DXMatrix* __stdcall D3DXMatrixScaling(D3DXMatrix* pOut, float fX, float fY, float fZ);                         // 0x00669a0d
D3DXMatrix* __stdcall D3DXMatrixLookAtLH(D3DXMatrix* pOut, const D3DXVector3* pEye, const D3DXVector3* pAt,
                                         const D3DXVector3* pUp);                                                // 0x0066a021
D3DXMatrix* __stdcall D3DXMatrixOrthoLH(D3DXMatrix* pOut, float fWidth, float fHeight, float fNear, float fFar);   // 0x0066a169
}

#endif // GAME_D3DX_MATH_H
