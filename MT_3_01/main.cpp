#define NOMINMAX
#include <Novice.h>
#define _USE_MATH_DEFINES
#include <cmath>
#include <algorithm>
#include "imgui.h"

const char kWindowTitle[] = "GC2A_06_ヤナカ_ユウマ_演算子オーバーロード";

// 3次元ベクトル構造体
struct Vector3 {
    float x;
    float y;
    float z;
};

// 4x4行列の構造体
struct Matrix4x4 {
    float m[4][4];
};

// ======================
// Vector3 演算子オーバーロード
// ======================

// 加算
Vector3 operator+(const Vector3& v1, const Vector3& v2) {
    return { v1.x + v2.x, v1.y + v2.y, v1.z + v2.z };
}

// 減算
Vector3 operator-(const Vector3& v1, const Vector3& v2) {
    return { v1.x - v2.x, v1.y - v2.y, v1.z - v2.z };
}

// スカラー倍（Vector * float）
Vector3 operator*(const Vector3& v, float s) {
    return { v.x * s, v.y * s, v.z * s };
}

// スカラー倍（float * Vector）
Vector3 operator*(float s, const Vector3& v) {
    return { v.x * s, v.y * s, v.z * s };
}

// ======================
// Matrix4x4 演算子オーバーロード
// ======================

// 行列の積
Matrix4x4 operator*(const Matrix4x4& m1, const Matrix4x4& m2) {
    Matrix4x4 result = {};
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            for (int k = 0; k < 4; ++k) {
                result.m[i][j] += m1.m[i][k] * m2.m[k][j];
            }
        }
    }
    return result;
}

// ======================
// 既存のヘルパー関数
// ======================

// 単位行列
Matrix4x4 MakeIdentity4x4() {
    Matrix4x4 result;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
    return result;
}

// X回転
Matrix4x4 MakeRotateXMatrix(float radian) {
    Matrix4x4 result = MakeIdentity4x4();
    result.m[1][1] = std::cos(radian);
    result.m[1][2] = std::sin(radian);
    result.m[2][1] = -std::sin(radian);
    result.m[2][2] = std::cos(radian);
    return result;
}

// Y回転
Matrix4x4 MakeRotateYMatrix(float radian) {
    Matrix4x4 result = MakeIdentity4x4();
    result.m[0][0] = std::cos(radian);
    result.m[0][2] = -std::sin(radian);
    result.m[2][0] = std::sin(radian);
    result.m[2][2] = std::cos(radian);
    return result;
}

// Z回転
Matrix4x4 MakeRotateZMatrix(float radian) {
    Matrix4x4 result = MakeIdentity4x4();
    result.m[0][0] = std::cos(radian);
    result.m[0][1] = std::sin(radian);
    result.m[1][0] = -std::sin(radian);
    result.m[1][1] = std::cos(radian);
    return result;
}

// Windowsアプリ
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    Novice::Initialize(kWindowTitle, 1280, 720);

    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    while (Novice::ProcessMessage() == 0) {
        Novice::BeginFrame();
        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        // テストデータ（資料の例）
        Vector3 a{ 0.2f, 1.0f, 0.0f };
        Vector3 b{ 2.4f, 3.1f, 1.2f };
        Vector3 c = a + b;
        Vector3 d = a - b;
        Vector3 e = a * 2.4f;

        Vector3 rotate{ 0.4f, 1.43f, -0.8f };
        Matrix4x4 rotateXMatrix = MakeRotateXMatrix(rotate.x);
        Matrix4x4 rotateYMatrix = MakeRotateYMatrix(rotate.y);
        Matrix4x4 rotateZMatrix = MakeRotateZMatrix(rotate.z);
        Matrix4x4 rotateMatrix = rotateXMatrix * rotateYMatrix * rotateZMatrix;

        // ImGuiで結果を表示
        ImGui::Begin("Window");
        ImGui::Text("c:%.6f, %.6f, %.6f", c.x, c.y, c.z);
        ImGui::Text("d:%.6f, %.6f, %.6f", d.x, d.y, d.z);
        ImGui::Text("e:%.6f, %.6f, %.6f", e.x, e.y, e.z);
        ImGui::Text(
            "matrix:\n"
            "%.6f, %.6f, %.6f, %.6f\n"
            "%.6f, %.6f, %.6f, %.6f\n"
            "%.6f, %.6f, %.6f, %.6f\n"
            "%.6f, %.6f, %.6f, %.6f",
            rotateMatrix.m[0][0], rotateMatrix.m[0][1], rotateMatrix.m[0][2], rotateMatrix.m[0][3],
            rotateMatrix.m[1][0], rotateMatrix.m[1][1], rotateMatrix.m[1][2], rotateMatrix.m[1][3],
            rotateMatrix.m[2][0], rotateMatrix.m[2][1], rotateMatrix.m[2][2], rotateMatrix.m[2][3],
            rotateMatrix.m[3][0], rotateMatrix.m[3][1], rotateMatrix.m[3][2], rotateMatrix.m[3][3]
        );
        ImGui::End();

        Novice::EndFrame();

        if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
            break;
        }
    }

    Novice::Finalize();
    return 0;
}