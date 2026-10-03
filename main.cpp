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
Vector2 operator*(float s, const Vector2& v) { return {v.x * s, v.y * s}; }

// 2次ベジェ曲線の位置
Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {
	float u = 1.0f - t;
	return u * u * p0 + 2.0f * u * t * p1 + t * t * p2;
}

// 2次ベジェ曲線の接線ベクトル
Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {
	float u = 1.0f - t;
	return 2.0f * u * (p1 - p0) + 2.0f * t * (p2 - p1);
}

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


	// 道の制御点（画面座標)
	Vector2 p0 = {200.0f, 570.0f};
	Vector2 p1 = {800.0f, 70.0f};
	Vector2 p2 = {1080.0f, 570.0f};

	// 曲線上の位置を表すパラメータ (0〜1)
	float t = 0.0f;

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

		// t の位置と、その場所の接線ベクトル
		Vector2 point = Bezier(p0, p1, p2, t);             // 曲線上の点 B(t)
		Vector2 tangent = BezierDerivative(p0, p1, p2, t); // 接線ベクトル B'(t)

		// 向きの線の先端（正規化して120倍）
		const float kArrowLength = 120.0f;
		Vector2 arrowEnd = point + Normalize(tangent) * kArrowLength;

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		
		// 道を kRoadSegments 本の線に分けて描く
		const int kRoadSegments = 64;

		for (int i = 0; i < kRoadSegments; ++i) {
			float t0 = static_cast<float>(i) / static_cast<float>(kRoadSegments);
			float t1 = static_cast<float>(i + 1) / static_cast<float>(kRoadSegments);

			Vector2 c0 = Bezier(p0, p1, p2, t0);
			Vector2 c1 = Bezier(p0, p1, p2, t1);

			Novice::DrawLine(static_cast<int>(c0.x), static_cast<int>(c0.y), static_cast<int>(c1.x), static_cast<int>(c1.y), WHITE);
		}

		// 向きの線
		Novice::DrawLine(static_cast<int>(point.x), static_cast<int>(point.y), static_cast<int>(arrowEnd.x), static_cast<int>(arrowEnd.y), RED);

		// 曲線上の点
		Novice::DrawEllipse(static_cast<int>(point.x), static_cast<int>(point.y), 8, 8, 0.0f, 0xFFA500FF, kFillModeSolid);

		// ImGui で t と p1 を操作
		ImGui::Begin("Bezier");
		ImGui::SliderFloat("t", &t, 0.0f, 1.0f);
		ImGui::SliderFloat("p1.x", &p1.x, 400.0f, 880.0f);
		ImGui::SliderFloat("p1.y", &p1.y, 20.0f, 570.0f);
		ImGui::Text("B(t)  : (%.1f, %.1f)", point.x, point.y);
		ImGui::Text("B'(t) : (%.1f, %.1f)", tangent.x, tangent.y);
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
