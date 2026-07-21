#define NOMINMAX
#include <Novice.h>
#define _USE_MATH_DEFINES
#include <cmath>
#include <algorithm>
#include "imgui.h"

const char kWindowTitle[] = "GC2A_06_ヤナカ_ユウマ_階層構造";

// 3次元ベクトル構造体
struct Vector3 {
    float x;
    float y;
    float z;
};

// 球構造体
struct Sphere {
    Vector3 center;
    float radius;
};

// 4x4行列の構造体
struct Matrix4x4 {
    float m[4][4];
};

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

// スケール
Matrix4x4 MakeScaleMatrix(const Vector3& scale) {
    Matrix4x4 result = MakeIdentity4x4();
    result.m[0][0] = scale.x;
    result.m[1][1] = scale.y;
    result.m[2][2] = scale.z;
    return result;
}

// 平行移動
Matrix4x4 MakeTranslateMatrix(const Vector3& translate) {
    Matrix4x4 result = MakeIdentity4x4();
    result.m[3][0] = translate.x;
    result.m[3][1] = translate.y;
    result.m[3][2] = translate.z;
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

// 行列積
Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2) {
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

// アフィン
Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate) {
    Matrix4x4 s = MakeScaleMatrix(scale);
    Matrix4x4 rx = MakeRotateXMatrix(rotate.x);
    Matrix4x4 ry = MakeRotateYMatrix(rotate.y);
    Matrix4x4 rz = MakeRotateZMatrix(rotate.z);
    Matrix4x4 r = Multiply(rx, Multiply(ry, rz));
    Matrix4x4 linear = Multiply(s, r);
    Matrix4x4 result = linear;
    result.m[3][0] = translate.x;
    result.m[3][1] = translate.y;
    result.m[3][2] = translate.z;
    result.m[3][3] = 1.0f;
    return result;
}

// 透視投影
Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip) {
    Matrix4x4 result = MakeIdentity4x4();
    float cot = 1.0f / std::tan(fovY / 2.0f);
    result.m[0][0] = cot / aspectRatio;
    result.m[1][1] = cot;
    result.m[2][2] = farClip / (farClip - nearClip);
    result.m[2][3] = 1.0f;
    result.m[3][2] = -nearClip * farClip / (farClip - nearClip);
    result.m[3][3] = 0.0f;
    return result;
}

// ビューポート
Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {
    Matrix4x4 result = MakeIdentity4x4();
    result.m[0][0] = width / 2.0f;
    result.m[1][1] = -height / 2.0f;
    result.m[2][2] = maxDepth - minDepth;
    result.m[3][0] = left + width / 2.0f;
    result.m[3][1] = top + height / 2.0f;
    result.m[3][2] = minDepth;
    return result;
}

// ベクトル変換
Vector3 Transform(const Vector3& vector, const Matrix4x4& matrix) {
    Vector3 result;
    result.x = vector.x * matrix.m[0][0] + vector.y * matrix.m[1][0] + vector.z * matrix.m[2][0] + matrix.m[3][0];
    result.y = vector.x * matrix.m[0][1] + vector.y * matrix.m[1][1] + vector.z * matrix.m[2][1] + matrix.m[3][1];
    result.z = vector.x * matrix.m[0][2] + vector.y * matrix.m[1][2] + vector.z * matrix.m[2][2] + matrix.m[3][2];
    float w = vector.x * matrix.m[0][3] + vector.y * matrix.m[1][3] + vector.z * matrix.m[2][3] + matrix.m[3][3];
    if (w != 0.0f) {
        result.x /= w;
        result.y /= w;
        result.z /= w;
    }
    return result;
}

// 逆行列
Matrix4x4 Inverse(const Matrix4x4& m) {
    Matrix4x4 result = m;
    result.m[0][0] = m.m[0][0]; result.m[0][1] = m.m[1][0]; result.m[0][2] = m.m[2][0];
    result.m[1][0] = m.m[0][1]; result.m[1][1] = m.m[1][1]; result.m[1][2] = m.m[2][1];
    result.m[2][0] = m.m[0][2]; result.m[2][1] = m.m[1][2]; result.m[2][2] = m.m[2][2];
    result.m[3][0] = -(m.m[0][0] * m.m[3][0] + m.m[0][1] * m.m[3][1] + m.m[0][2] * m.m[3][2]);
    result.m[3][1] = -(m.m[1][0] * m.m[3][0] + m.m[1][1] * m.m[3][1] + m.m[1][2] * m.m[3][2]);
    result.m[3][2] = -(m.m[2][0] * m.m[3][0] + m.m[2][1] * m.m[3][1] + m.m[2][2] * m.m[3][2]);
    return result;
}

// グリッド描画
void DrawGrid(const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix) {
    const float kGridHalfWidth = 2.0f;
    const uint32_t kSubdivision = 10;
    const float kGridEvery = (kGridHalfWidth * 2.0f) / float(kSubdivision);

    for (uint32_t xIndex = 0; xIndex <= kSubdivision; ++xIndex) {
        float x = -kGridHalfWidth + xIndex * kGridEvery;
        Vector3 start = Transform({ x, 0.0f, -kGridHalfWidth }, viewProjectionMatrix);
        Vector3 end = Transform({ x, 0.0f, kGridHalfWidth }, viewProjectionMatrix);
        Vector3 screenStart = Transform(start, viewportMatrix);
        Vector3 screenEnd = Transform(end, viewportMatrix);
        Novice::DrawLine((int)screenStart.x, (int)screenStart.y, (int)screenEnd.x, (int)screenEnd.y, 0xAAAAAAFF);
    }

    for (uint32_t zIndex = 0; zIndex <= kSubdivision; ++zIndex) {
        float z = -kGridHalfWidth + zIndex * kGridEvery;
        Vector3 start = Transform({ -kGridHalfWidth, 0.0f, z }, viewProjectionMatrix);
        Vector3 end = Transform({ kGridHalfWidth, 0.0f, z }, viewProjectionMatrix);
        Vector3 screenStart = Transform(start, viewportMatrix);
        Vector3 screenEnd = Transform(end, viewportMatrix);
        Novice::DrawLine((int)screenStart.x, (int)screenStart.y, (int)screenEnd.x, (int)screenEnd.y, 0xAAAAAAFF);
    }
}

// 球描画
void DrawSphere(const Sphere& sphere, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
    const uint32_t kSubdivision = 12;
    const float kLonEvery = 2.0f * float(M_PI) / float(kSubdivision);
    const float kLatEvery = float(M_PI) / float(kSubdivision);
    for (uint32_t latIndex = 0; latIndex < kSubdivision; ++latIndex) {
        float lat = -float(M_PI) / 2.0f + latIndex * kLatEvery;
        for (uint32_t lonIndex = 0; lonIndex < kSubdivision; ++lonIndex) {
            float lon = lonIndex * kLonEvery;
            float x0 = sphere.radius * std::cos(lat) * std::cos(lon);
            float y0 = sphere.radius * std::sin(lat);
            float z0 = sphere.radius * std::cos(lat) * std::sin(lon);
            Vector3 a = { sphere.center.x + x0, sphere.center.y + y0, sphere.center.z + z0 };

            float lonNext = lon + kLonEvery;
            float x1 = sphere.radius * std::cos(lat) * std::cos(lonNext);
            float z1 = sphere.radius * std::cos(lat) * std::sin(lonNext);
            Vector3 b = { sphere.center.x + x1, sphere.center.y + y0, sphere.center.z + z1 };

            float latNext = lat + kLatEvery;
            float y2 = sphere.radius * std::sin(latNext);
            float x2 = sphere.radius * std::cos(latNext) * std::cos(lon);
            float z2 = sphere.radius * std::cos(latNext) * std::sin(lon);
            Vector3 c = { sphere.center.x + x2, sphere.center.y + y2, sphere.center.z + z2 };

            Vector3 screenA = Transform(Transform(a, viewProjectionMatrix), viewportMatrix);
            Vector3 screenB = Transform(Transform(b, viewProjectionMatrix), viewportMatrix);
            Vector3 screenC = Transform(Transform(c, viewProjectionMatrix), viewportMatrix);

            Novice::DrawLine((int)screenA.x, (int)screenA.y, (int)screenB.x, (int)screenB.y, color);
            Novice::DrawLine((int)screenA.x, (int)screenA.y, (int)screenC.x, (int)screenC.y, color);
        }
    }
}

// Windowsアプリ
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    Novice::Initialize(kWindowTitle, 1280, 720);

    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    // カメラ
    Vector3 cameraTranslate = { 0.0f, 1.9f, -6.49f };
    Vector3 cameraRotate = { 0.26f, 0.0f, 0.0f };

    // 実装例の初期値
    // [0]:肩  [1]:肘  [2]:手
    Vector3 translates[3] = {
        {0.2f, 1.0f, 0.0f},
        {0.4f, 0.0f, 0.0f},
        {0.3f, 0.0f, 0.0f}
    };
    Vector3 rotates[3] = {
        {0.0f, 0.0f, -0.8f},
        {0.0f, 0.0f, -1.4f},
        {0.0f, 0.0f, 0.0f}
    };
    Vector3 scales[3] = {
        {1.0f, 1.0f, 1.0f},
        {1.0f, 1.0f, 1.0f},
        {1.0f, 1.0f, 1.0f}
    };

    while (Novice::ProcessMessage() == 0) {
        Novice::BeginFrame();
        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        // ImGui
        ImGui::Begin("Window");
        ImGui::DragFloat3("translates[0]", &translates[0].x, 0.01f);
        ImGui::DragFloat3("rotates[0]", &rotates[0].x, 0.01f);
        ImGui::DragFloat3("scales[0]", &scales[0].x, 0.01f);
        ImGui::DragFloat3("translates[1]", &translates[1].x, 0.01f);
        ImGui::DragFloat3("rotates[1]", &rotates[1].x, 0.01f);
        ImGui::DragFloat3("scales[1]", &scales[1].x, 0.01f);
        ImGui::DragFloat3("translates[2]", &translates[2].x, 0.01f);
        ImGui::DragFloat3("rotates[2]", &rotates[2].x, 0.01f);
        ImGui::DragFloat3("scales[2]", &scales[2].x, 0.01f);
        ImGui::End();

        // 階層構造のワールド行列を計算
        Matrix4x4 localMatrices[3];
        Matrix4x4 worldMatrices[3];

        for (int i = 0; i < 3; ++i) {
            localMatrices[i] = MakeAffineMatrix(scales[i], rotates[i], translates[i]);
        }

        // 肩（親なし）
        worldMatrices[0] = localMatrices[0];
        // 肘（肩の子）
        worldMatrices[1] = Multiply(worldMatrices[0], localMatrices[1]);
        // 手（肘の子）
        worldMatrices[2] = Multiply(worldMatrices[1], localMatrices[2]);

        // 各関節のワールド位置を取得（原点を変換）
        Vector3 jointPositions[3];
        for (int i = 0; i < 3; ++i) {
            jointPositions[i] = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[i]);
        }

        // 行列
        Matrix4x4 cameraMatrix = MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, cameraRotate, cameraTranslate);
        Matrix4x4 viewMatrix = Inverse(cameraMatrix);
        Matrix4x4 projectionMatrix = MakePerspectiveFovMatrix(0.45f, 1280.0f / 720.0f, 0.1f, 100.0f);
        Matrix4x4 viewProjectionMatrix = Multiply(viewMatrix, projectionMatrix);
        Matrix4x4 viewportMatrix = MakeViewportMatrix(0.0f, 0.0f, 1280.0f, 720.0f, 0.0f, 1.0f);

        // グリッド描画
        DrawGrid(viewProjectionMatrix, viewportMatrix);

        // 関節を球で描画
        // 肩：赤
        Sphere shoulder = { jointPositions[0], 0.05f };
        DrawSphere(shoulder, viewProjectionMatrix, viewportMatrix, RED);

        // 肘：緑
        Sphere elbow = { jointPositions[1], 0.05f };
        DrawSphere(elbow, viewProjectionMatrix, viewportMatrix, GREEN);

        // 手：青
        Sphere hand = { jointPositions[2], 0.05f };
        DrawSphere(hand, viewProjectionMatrix, viewportMatrix, BLUE);

        // 肩-肘、肘-手の線を描画
        Vector3 screenShoulder = Transform(Transform(jointPositions[0], viewProjectionMatrix), viewportMatrix);
        Vector3 screenElbow = Transform(Transform(jointPositions[1], viewProjectionMatrix), viewportMatrix);
        Vector3 screenHand = Transform(Transform(jointPositions[2], viewProjectionMatrix), viewportMatrix);

        Novice::DrawLine((int)screenShoulder.x, (int)screenShoulder.y, (int)screenElbow.x, (int)screenElbow.y, WHITE);
        Novice::DrawLine((int)screenElbow.x, (int)screenElbow.y, (int)screenHand.x, (int)screenHand.y, WHITE);

        Novice::EndFrame();

        if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
            break;
        }
    }

    Novice::Finalize();
    return 0;
}