#include <Novice.h>
#define _USE_MATH_DEFINES
#include <math.h>

const char kWindowTitle[] = "GC2A_06_ヤナカ_ユウマ_4x4行列関数";

// 4x4行列の構造体（行ベクトル形式）
struct Matrix4x4 {
    float m[4][4];
};

// 単位行列の作成
Matrix4x4 MakeIdentity4x4() {
    Matrix4x4 result;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
    return result;
}

// 行列の加法
Matrix4x4 Add(const Matrix4x4& m1, const Matrix4x4& m2) {
    Matrix4x4 result;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = m1.m[i][j] + m2.m[i][j];
        }
    }
    return result;
}

// 行列の減法
Matrix4x4 Subtract(const Matrix4x4& m1, const Matrix4x4& m2) {
    Matrix4x4 result;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = m1.m[i][j] - m2.m[i][j];
        }
    }
    return result;
}

// 行列の積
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

// 転置行列
Matrix4x4 Transpose(const Matrix4x4& m) {
    Matrix4x4 result;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = m.m[j][i];
        }
    }
    return result;
}

// 逆行列（ガウス・ジョルダン法）
Matrix4x4 Inverse(const Matrix4x4& m) {
    Matrix4x4 result = m;
    Matrix4x4 identity = MakeIdentity4x4();

    for (int i = 0; i < 4; ++i) {
        // ピボットが0の場合は簡易的に単位行列を返す
        if (result.m[i][i] == 0.0f) {
            return MakeIdentity4x4();
        }

        float pivot = result.m[i][i];
        for (int j = 0; j < 4; ++j) {
            result.m[i][j] = static_cast<float>(result.m[i][j] / pivot);
            identity.m[i][j] = static_cast<float>(identity.m[i][j] / pivot);
        }

        for (int k = 0; k < 4; ++k) {
            if (k != i) {
                float factor = result.m[k][i];
                for (int j = 0; j < 4; ++j) {
                    result.m[k][j] -= factor * result.m[i][j];
                    identity.m[k][j] -= factor * identity.m[i][j];
                }
            }
        }
    }
    return identity;
}

// 行列の画面表示関数
static const int kRowHeight = 20;
static const int kColumnWidth = 60;

void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label) {
    Novice::ScreenPrintf(x, y, "%s", label);
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            Novice::ScreenPrintf(
                x + column * kColumnWidth,
                y + (row + 1) * kRowHeight,
                "%6.02f", matrix.m[row][column]
            );
        }
    }
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

    // ライブラリの初期化
    Novice::Initialize(kWindowTitle, 1280, 720);

    // キー入力結果を受け取る箱
    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    // 行列
    Matrix4x4 m1 = {
        3.2f, 0.7f, 9.6f, 4.4f,
        5.5f, 1.3f, 7.8f, 2.1f,
        6.9f, 8.0f, 2.6f, 1.0f,
        0.5f, 7.2f, 5.1f, 3.3f
    };

    Matrix4x4 m2 = {
        4.1f, 6.5f, 3.3f, 2.2f,
        8.8f, 0.6f, 9.9f, 7.7f,
        1.1f, 5.5f, 6.6f, 0.0f,
        3.3f, 9.9f, 8.8f, 2.2f
    };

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

        Matrix4x4 resultAdd = Add(m1, m2);
        Matrix4x4 resultSubtract = Subtract(m1, m2);
        Matrix4x4 resultMultiply = Multiply(m1, m2);
        Matrix4x4 inverseM1 = Inverse(m1);
        Matrix4x4 inverseM2 = Inverse(m2);
        Matrix4x4 transposeM1 = Transpose(m1);
        Matrix4x4 transposeM2 = Transpose(m2);
        Matrix4x4 identity = MakeIdentity4x4();

        ///
        /// ↑更新処理ここまで
        ///

        ///
        /// ↓描画処理ここから
        ///
        int x = 0;

        // Add
        MatrixScreenPrintf(x, 0, resultAdd, "Add");

        // Subtract
        MatrixScreenPrintf(x, kRowHeight * 6, resultSubtract, "Subtract");

        // Multiply
        MatrixScreenPrintf(x, kRowHeight * 12, resultMultiply, "Multiply");

        // inverseM1
        MatrixScreenPrintf(x, kRowHeight * 18, inverseM1, "inverseM1");

        // inverseM2
        MatrixScreenPrintf(x, kRowHeight * 24, inverseM2, "inverseM2");

        // transposeM1（右側）
        MatrixScreenPrintf(x + kColumnWidth * 5, 0, transposeM1, "transposeM1");

        // transposeM2（右側）
        MatrixScreenPrintf(x + kColumnWidth * 5, kRowHeight * 6, transposeM2, "transposeM2");

        // identity（右側下）
        MatrixScreenPrintf(x + kColumnWidth * 5, kRowHeight * 12, identity, "identity");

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