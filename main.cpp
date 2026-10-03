#include "Novice.h"
#include "imgui.h"
#include <cmath>

const char kWindowTitle[] = "LE2B_ウスイ_ナナミ";

// デバッグ用描画関数
static const int kRowHeight = 20;

// 高さを返す関数 (⅛x³ + ¼x²)
float f(float x) { return 0.125f * x * x * x + 0.25f * x * x; }

// 導関数 (⅜x² + ½x)   ★絶対テストに出る!!
float fPrime(float x) { return 0.375f * x * x + 0.5f * x; }

struct Vector2 {
	float x = 0.0f;
	float y = 0.0f;
};

Vector2 Normalize(const Vector2& v) {
	float length = std::sqrtf(v.x * v.x + v.y * v.y);
	return {v.x / length, v.y / length};
}

// 演算子
Vector2 operator+(const Vector2& v1, const Vector2& v2) { return {v1.x + v2.x, v1.y + v2.y}; } // Vector2同士の加算
Vector2 operator-(const Vector2& v1, const Vector2& v2) { return {v1.x - v2.x, v1.y - v2.y}; } // Vector2同士の減算
Vector2 operator*(const Vector2& v, float s) { return {v.x * s, v.y * s}; }                    // Vector2の乗算

// 描画用の定数
const float kOriginX = 400.0f;        // 台の始点の画面X
const float kOriginY = 640.0f;        // 台の始点の画面Y
const float kPixelsPerMeter = 240.0f; // 1m = 240px

// 移動用
const float kMoveSpeed = 1.0f;
const float kDeltaTime = 1.0f / 60.0f;

// タイヤ
const float kBodyHalfLength = 0.15f; // 斜体の長さの半分
const int kWeelRadius = 10;          // 車輪の半径

// ワールド座標 → スクリーン座標
Vector2 ToScreen(const Vector2& world) { return {kOriginX + kPixelsPerMeter * world.x, kOriginY - kPixelsPerMeter * world.y}; }

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// バイク位置
	float bikeX = 0.0f;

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

		// 移動処理
		if (keys[DIK_D]) {
			bikeX += kMoveSpeed * kDeltaTime;
		}

		if (keys[DIK_A]) {
			bikeX -= kMoveSpeed * kDeltaTime;
		}

		// 台の範囲
		if (bikeX < 0.0f) {
			bikeX = 0.0f;
		}

		if (bikeX > 2) {
			bikeX = 2.0f;
		}

		Vector2 position{bikeX, f(bikeX)};
		float slope = fPrime(bikeX);
		Vector2 forward = Normalize({1.0f, slope});
		Vector2 back = position - forward * kBodyHalfLength;
		Vector2 front = position + forward * kBodyHalfLength;

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		const int kDivision = 200; // 台の折れ線の分割数

		for (int i = 0; i < kDivision; i++) {
			// 始点と終点の x
			float x0 = 2.0f / kDivision * (float)i;
			float x1 = 2.0f / kDivision * (float)(i + 1);

			// ワールド座標の点
			Vector2 p0 = ToScreen({x0, f(x0)});
			Vector2 p1 = ToScreen({x1, f(x1)});

			// 線で結ぶ
			Novice::DrawLine((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, WHITE);
		}

		// バイクの描画
		Vector2 backScreen = ToScreen(back);   // 後輪
		Vector2 frontScreen = ToScreen(front); // 前輪

		// 車体
		Novice::DrawLine((int)backScreen.x, (int)backScreen.y, (int)frontScreen.x, (int)frontScreen.y, RED);

		// 車輪
		Novice::DrawEllipse((int)backScreen.x, (int)backScreen.y, kWeelRadius, kWeelRadius, 0.0f, WHITE, kFillModeSolid);
		Novice::DrawEllipse((int)frontScreen.x, (int)frontScreen.y, kWeelRadius, kWeelRadius, 0.0f, WHITE, kFillModeSolid);

		// 地面（y = 0 の横線）
		Vector2 ground = ToScreen({0.0f, 0.0f});
		Novice::DrawLine(0, (int)ground.y, 1280, (int)ground.y, WHITE);

		// 台の右端（x = 2 の縦線）
		Vector2 wallBottom = ToScreen({2.0f, 0.0f});
		Vector2 wallTop = ToScreen({2.0f, f(2.0f)});
		Novice::DrawLine((int)wallBottom.x, (int)wallBottom.y, (int)wallTop.x, (int)wallTop.y, WHITE);

		// デバッグ表示
		ImGui::Begin("Jump Ramp");
		ImGui::Text("A / D : move");
		ImGui::Text("x: %.3f", bikeX);
		ImGui::Text("f'(x): %.3f", slope);
		ImGui::Text("Forward: (%.3f, %.3f)", forward.x, forward.y);
		ImGui::End();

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
