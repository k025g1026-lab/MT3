#include <Novice.h>

#define _USE_MATH_DEFINES
#include <math.h>

const char kWindowTitle[] = "GC1A_09_ヤナカ_ユウマ_3Dベクトル_";

// 3次元ベクトル構造体
struct Vector3 {
    float x, y, z;
};

// 加算
Vector3 Add(const Vector3& v1, const Vector3& v2) {
    Vector3 result;
    result.x = v1.x + v2.x;
    result.y = v1.y + v2.y;
    result.z = v1.z + v2.z;
    return result;
}

// 減算
Vector3 Subtract(const Vector3& v1, const Vector3& v2) {
    Vector3 result;
    result.x = v1.x - v2.x;
    result.y = v1.y - v2.y;
    result.z = v1.z - v2.z;
    return result;
}

// スカラー倍
Vector3 Multiply(float scalar, const Vector3& v) {
    Vector3 result;
    result.x = scalar * v.x;
    result.y = scalar * v.y;
    result.z = scalar * v.z;
    return result;
}

// 内積
float Dot(const Vector3& v1, const Vector3& v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

// 長さ（ノルム）
float Length(const Vector3& v) {
    return static_cast<float>(sqrt(Dot(v, v)));
}

// 正規化
Vector3 Normalize(const Vector3& v) {
    float len = Length(v);
    if (len != 0.0f) {
        Vector3 result;
        result.x = v.x / len;
        result.y = v.y / len;
        result.z = v.z / len;
        return result;
    }
    // ゼロベクトルの場合はそのまま返す
    return v;
}

// 3次元ベクトルの画面表示（2次元版と同様の形式）
static const int kColumnWidth = 60;

void VectorScreenPrintf(int x, int y, const Vector3& vector, const char* label) {
    Novice::ScreenPrintf(x, y, "%.02f", vector.x);
    Novice::ScreenPrintf(x + kColumnWidth, y, "%.02f", vector.y);
    Novice::ScreenPrintf(x + kColumnWidth * 2, y, "%.02f", vector.z);
    Novice::ScreenPrintf(x + kColumnWidth * 3, y, "%s", label);
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    // ライブラリの初期化
    Novice::Initialize(kWindowTitle, 1280, 720);

    // キー入力結果を受け取る箱
    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    // ウィンドウの×ボタンが押されるまでループ
    while (Novice::ProcessMessage() == 0) {
        // フレームの開始
        Novice::BeginFrame();

        // キー入力を受け取る
        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        ///
        /// ↓更新処理ここから
        ///

        // テスト用ベクトル
        Vector3 v1 = { 1.0f, 3.0f, -5.0f };
        Vector3 v2 = { 4.0f, -1.0f, 2.0f };
        float k = 4.0f;

        // 各種演算
        Vector3 resultAdd = Add(v1, v2);
        Vector3 resultSubtract = Subtract(v1, v2);
        Vector3 resultMultiply = Multiply(k, v1);
        float resultDot = Dot(v1, v2);
        float resultLength = Length(v1);
        Vector3 resultNormalize = Normalize(v2);

        ///
        /// ↑更新処理ここまで
        ///

        ///
        /// ↓描画処理ここから
        ///

        int kRowHeight = 20;  // 行間隔

        // 計算結果の表示
        VectorScreenPrintf(0, kRowHeight * 0, resultAdd, " : Add");
        VectorScreenPrintf(0, kRowHeight * 1, resultSubtract, " : Subtract");
        VectorScreenPrintf(0, kRowHeight * 2, resultMultiply, " : Multiply");

        // 内積
        Novice::ScreenPrintf(0, kRowHeight * 3, "%.02f", resultDot);
        Novice::ScreenPrintf(0 + kColumnWidth * 3, kRowHeight * 3, " : Dot");

        // 長さ（ノルム）
        Novice::ScreenPrintf(0, kRowHeight * 4, "%.02f", resultLength);
        Novice::ScreenPrintf(0 + kColumnWidth * 3, kRowHeight * 4, " : Length");

        // 正規化結果
        VectorScreenPrintf(0, kRowHeight * 5, resultNormalize, " : Normalize");

        ///
        /// ↑描画処理ここまで
        ///

        // フレームの終了
        Novice::EndFrame();

        // ESCキーが押されたらループを抜ける
        if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
            break;
        }
    }

    // ライブラリの終了
    Novice::Finalize();
    return 0;
}