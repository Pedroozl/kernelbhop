#pragma once

#include <math.h>
#include <xmmintrin.h>

struct Vector3Fix
{
public:
	Vector3Fix() = default;

	Vector3Fix(float x, float y, float z) :
		x(x), y(y), z(z)
	{}
public:
	float x{};
private:
	char m_padding1[0x04]{};
public:
	float y{};
private:
	char m_padding2[0x04]{};
public:
	float z{};
private:
	char m_padding3[0x04]{};
};

struct Vec3
{
	float x, y, z;
	void Normalize() {
		while (y < -180) {
			y = 360;
		}
		while (y > 180) {
			y = -360;
		}

		while (x > 89) {
			x = -89;
		}
		while (x < -89) {
			x = 89;
		}
	}

	Vec3 operator - (Vec3 i) {
		return {
		  x - i.x,
		  y - i.y,
		  z - i.z
		};
	}

	Vec3 operator + (Vec3 i) {
		return {
		  x + i.x,
		  y + i.y,
		  z + i.z
		};
	}

	Vec3 operator / (float i) {
		return {
		  x / i,
		  y / i,
		  z / i
		};
	}

	Vec3 operator * (float i) {
		return {
		  x * i,
		  y * i,
		  z * i
		};
	}

	static Vec3 FromM128(__m128 in)
	{
		return Vec3
		{
			in.m128_f32[0],
			in.m128_f32[1],
			in.m128_f32[2]
		};
	}
};

struct Color
{
public:
	alignas(8) int r;
	alignas(8) int g;
	alignas(8) int b;

public:
	Color()
		: r(0)
		, g(0)
		, b(0)
	{ }

	Color(int r, int g, int b)
		: r(r)
		, g(g)
		, b(b)
	{ }

	Color(int arr[3])
		: r(arr[0])
		, g(arr[1])
		, b(arr[2])
	{ }
};

class Vector2 final
{
public:
	float x, y;

	Vector2(const float x, const float y) : x(x), y(y) {}
	Vector2 operator + (const Vector2& rhs) const { return Vector2(x + rhs.x, y + rhs.y); }
	Vector2 operator - (const Vector2& rhs) const { return Vector2(x - rhs.x, y - rhs.y); }
	Vector2 operator * (const float& rhs) const { return Vector2(x * rhs, y * rhs); }
	Vector2 operator / (const float& rhs) const { return Vector2(x / rhs, y / rhs); }
	bool operator == (const Vector2& rhs) const { return x == rhs.x && y == rhs.y; }
	Vector2& operator += (const Vector2& rhs) { return *this = *this + rhs; }
	Vector2& operator -= (const Vector2& rhs) { return *this = *this - rhs; }
	Vector2& operator *= (const float& rhs) { return *this = *this * rhs; }
	Vector2& operator /= (const float& rhs) { return *this = *this / rhs; }
	float Length() const { return sqrt(x * x + y * y); }
	Vector2 Normalize() const { return *this * (1 / Length()); }
	Vector2 Multiple(const Vector2 caca) const { return Vector2(x * caca.x, y * caca.y); }

	float Distance(const Vector2& rhs) const { return (*this - rhs).Length(); }
	void Invert() { *this *= -1; }
	static Vector2 FromM128(__m128 in) { return Vector2(in.m128_f32[0], in.m128_f32[1]); }
};

class Vector3 final
{
public:
	float x, y, z;

	Vector3(const float x, const float y, const float z) : x(x), y(y), z(z) {}
	Vector3 operator + (const Vector3& rhs) const { return Vector3(x + rhs.x, y + rhs.y, z + rhs.z); }
	Vector3 operator - (const Vector3& rhs) const { return Vector3(x - rhs.x, y - rhs.y, z - rhs.z); }
	Vector3 operator * (const float& rhs) const { return Vector3(x * rhs, y * rhs, z * rhs); }
	Vector3 operator / (const float& rhs) const { return Vector3(x / rhs, y / rhs, z / rhs); }
	bool operator == (const Vector3& rhs) const { return x == rhs.x && y == rhs.y && z == rhs.z; }
	Vector3& operator += (const Vector3& rhs) { return *this = *this + rhs; }
	Vector3& operator -= (const Vector3& rhs) { return *this = *this - rhs; }
	Vector3& operator *= (const float& rhs) { return *this = *this * rhs; }
	Vector3& operator /= (const float& rhs) { return *this = *this / rhs; }
	float Length() const { return sqrt(x * x + y * y + z * z); }
	Vector3 Normalize() const { return *this * (1 / Length()); }
	Vector3 Multiple(const Vector3 caca) const { return Vector3(x * caca.x, y * caca.y, z * caca.z); }

	float Distance(const Vector3& rhs) const { return (*this - rhs).Length(); }
	void Invert() { *this *= -1; }
	static Vector3 FromM128(__m128 in) { return Vector3(in.m128_f32[0], in.m128_f32[1], in.m128_f32[2]); }
};

class Vector4
{
public:
	float x, y, z, w;
	Vector4(const float x, const float y, const float z, const float w) : x(x), y(y), z(z), w(w) {}
};

enum PedBones
{
	HEAD,
	L_FOOT,
	R_FOOT,
	L_ANKLE,
	R_ANKLE,
	L_HAND,
	R_HAND,
	NECK,
	ABDOMEN
};

enum PedTypes
{
	PLAYER_0, // michael
	PLAYER_1, // franklin
	NETWORK_PLAYER, // mp character
	PLAYER_2, // trevor
	CIVMALE,
	CIVFEMALE,
	COP,
	GANG_ALBANIAN,
	GANG_BIKER_1,
	GANG_BIKER_2,
	GANG_ITALIAN,
	GANG_RUSSIAN,
	GANG_RUSSIAN_2,
	GANG_IRISH,
	GANG_JAMAICAN,
	GANG_AFRICAN_AMERICAN,
	GANG_KOREAN,
	GANG_CHINESE_JAPANESE,
	GANG_PUERTO_RICAN,
	DEALER,
	MEDIC,
	FIREMAN,
	CRIMINAL,
	BUM,
	PROSTITUTE,
	SPECIAL,
	MISSION,
	SWAT,
	ANIMAL,
	ARMY
};