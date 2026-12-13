#pragma once
#define _USE_MATH_DEFINES

#define SQ (x) ((x)* (x))

#include <cmath>
#include <iostream>

template <typename T>
static T Lerp(const T a, const T b, float t)
{
	return a * (1.0f - t) + (b * t);
}

class Vector3
{
public:
	Vector3()
	{
		x = y = z = 0.0f;
	}
	Vector3(float _x, float _y, float _z)
	{
		x = _x;
		y = _y;
		z = _z;
	}
	union
	{
		float v[3];
		struct
		{
			float x, y, z;
		};
	};

	float Length()
	{
		return (sqrt((x * x) + (y * y) + (z * z)));
	}
	float LengthSquared()
	{
		return (x * x) + (y * y) + (z * z);
	}

	Vector3 Normalized()
	{
		float len = 1.0f / sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
		return Vector3(x * len, y * len, z * len);
	}
	float NormalizedGetLength()
	{
		float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
		float len = 1.0f / length;
		v[0] *= len;
		v[1] *= len;
		v[2] *= len;
		return length;
	}

	float Dot(const Vector3& pVec)
	{
		return v[0] * pVec.v[0] + v[1] * pVec.v[1] + v[2] * pVec.v[2];
	}
	Vector3 Cross(const Vector3& v1)
	{
		return Vector3(v1.v[1] * v[2] - v1.v[2] * v[1],
						v1.v[2] * v[0] - v1.v[0] * v[2],
						v1.v[0] * v[1] - v1.v[1] * v[0]);
	}

	/*Vector3 Max(const Vector3& v1, const Vector3& v2)
	{
		return Vector3(std::max(v1.v[0], v2.v[0]),
						std::max(v1.v[1], v2.v[1]),
						std::max(v1.v[2], v2.v[2]));
	}
	float Max() const
	{
		return std::max(x, std::max(y, z));
	}
	Vector3 Min(const Vector3& v1, const Vector3& v2)
	{
		return Vector3(std::min(v1.v[0], v2.v[0]),
			std::min(v1.v[1], v2.v[1]),
			std::min(v1.v[2], v2.v[2]));
	}
	float Min() const
	{
		return std::min(x, std::min(y, z));
	}*/

#pragma region Vector3 Operators

	Vector3 operator+(const Vector3& pVec) const
	{
		return Vector3(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2]);
	}
	Vector3 operator+(const float val)
	{
		return Vector3(v[0] + val, v[1] + val, v[2] + val);
	}
	Vector3 operator-(const Vector3& pVec) const
	{
		return Vector3(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2]);
	}

	Vector3 operator-()
	{
		return Vector3(-v[0], -v[1], -v[2]);
	}

	Vector3 operator*(const Vector3& pVec)
	{
		return Vector3(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2]);
	}
	Vector3 operator*(const float val)
	{
		return Vector3(v[0] * val, v[1] * val, v[2] * val);
	}
	Vector3 operator/(const Vector3& pVec)
	{
		return Vector3(v[0] / pVec.v[0], v[1] / pVec.v[1], v[2] / pVec.v[2]);
	}
	Vector3 operator/(const float val)
	{
		return Vector3(v[0] / val, v[1] / val, v[2] / val);
	}

	Vector3& operator+=(const Vector3& pVec)
	{
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		return *this;
	}
	Vector3& operator+=(const float val)
	{
		v[0] += val;
		v[1] += val;
		v[2] += val;
		return *this;
	}
	Vector3& operator -=(const Vector3& pVec)
	{
		v[0] -= pVec.v[0];
		v[1] -= pVec.v[1];
		v[2] -= pVec.v[2];
		return *this;
	}
	Vector3& operator-=(const float val)
	{
		v[0] -= val;
		v[1] -= val;
		v[2] -= val;
		return *this;
	}

	Vector3& operator *=(const Vector3& pVec)
	{
		v[0] *= pVec.v[0];
		v[1] *= pVec.v[1];
		v[2] *= pVec.v[2];
		return *this;
	}
	Vector3& operator*=(const float val)
	{
		v[0] *= val;
		v[1] *= val;
		v[2] *= val;
		return *this;
	}
	Vector3& operator /=(const Vector3& pVec)
	{
		v[0] /= pVec.v[0];
		v[1] /= pVec.v[1];
		v[2] /= pVec.v[2];
		return *this;
	}
	Vector3& operator/=(const float val)
	{
		v[0] /= val;
		v[1] /= val;
		v[2] /= val;
		return *this;
	}
#pragma endregion
};

float Dot(const Vector3& v1, const Vector3& v2)
{
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

class Vector4
{
public:
	Vector4()
	{
		x = y = z = w = 0.0f;
	}
	Vector4(float _x, float _y, float _z, float _w)
	{
		x = _x;
		y = _y;
		z = _z;
		w = _w;
	}
	union
	{
		float v[4];
		struct
		{
			float x, y, z, w;
		};
	};

	Vector4 operator+(const Vector4& pVec) const
	{
		return Vector4(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2], v[3] + pVec.v[3]);
	}
	Vector4 operator+(const float val)
	{
		return Vector4(v[0] + val, v[1] + val, v[2] + val, v[3]);
	}
	Vector4 operator-(const Vector4& pVec) const
	{
		return Vector4(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2], v[3] - pVec.v[3]);
	}

	Vector4 operator-()
	{
		return Vector4(-v[0], -v[1], -v[2], -v[3]);
	}

	Vector4 operator*(const Vector4& pVec)
	{
		return Vector4(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2], v[3] * pVec.v[3]);
	}
	Vector4 operator*(const float val)
	{
		return Vector4(v[0] * val, v[1] * val, v[2] * val, v[3]);
	}
	Vector4 operator/(const Vector4& pVec)
	{
		return Vector4(v[0] / pVec.v[0], v[1] / pVec.v[1], v[2] / pVec.v[2], v[3] / pVec.v[3]);
	}
	Vector4 operator/(float w)
	{
		return Vector4(x / w, y / w, z / w, 1.0f / w);
	}
};

class Matrix
{
public:
	union
	{
		float a[4][4];
		float m[16];
	};

	Matrix()
	{
		Identity();
	}
	Matrix(float _aspect, float _fov, float _zNear, float _zFar)
	{
		Projection(_aspect, _fov, _zNear, _zFar);
	}
	Matrix(Vector3 _from, Vector3 _to, Vector3 _up)
	{
		LookAt(_from, _to, _up);
	}

	// Change to MemSet (faster)
	void Identity()
	{
		memset(m, 0, sizeof(m));
		a[0][0] = 1;
		a[1][1] = 1;
		a[2][2] = 1;
		a[3][3] = 1;
	}

	void Projection(float aspect, float fov, float zNear, float zFar)
	{
		memset(m, 0, sizeof(m));
		a[0][0] = 1 / (aspect * tan(fov / 2));
		a[1][1] = 1 / tan(fov / 2);
		a[2][2] = zFar / (zFar - zNear);
		a[2][3] = (-zFar * zNear) / (zFar - zNear);
		a[3][2] = 1;
	}

	void LookAt(const Vector3& from, const Vector3& to, const Vector3& up)
	{
		Vector3 dir = (to - from).Normalized();

		Vector3 right = Vector3(up.y * dir.z - up.z * dir.y,
								up.z * dir.x - up.x * dir.z,
								up.x * dir.y - up.y * dir.x).Normalized();

		Vector3 camUp = Vector3(dir.y * right.z - dir.z * right.y,
								dir.z * right.x - dir.x * right.z,
								dir.x * right.y - dir.y * right.x);

		memset(m, 0, sizeof(m));

		a[0][0] = right.x;
		a[0][1] = right.y;
		a[0][2] = right.z;
		a[0][3] = -Dot(from, right);

		a[1][0] = camUp.x;
		a[1][1] = camUp.y;
		a[1][2] = camUp.z;
		a[1][3] = -Dot(from, camUp);

		a[2][0] = dir.x;
		a[2][1] = dir.y;
		a[2][2] = dir.z;
		a[2][3] = -Dot(from, dir);

		a[3][3] = 1.0f;
	}

	Vector4 ToScreen(Vector4& point, float width, float height)
	{
		Vector4 p = Mul(point);
		p = p / p.w;
		Vector4 v{ ((p.x + 1) / 2) * width, (1 - (p.y + 1) / 2) * height, p.z, p.w };
		return v;
	}

	void Translate(const Vector3& v)
	{
		m[3] += v.x;
		m[7] += v.y;
		m[11] += v.z;
	}

	Vector3 GetTranslation()
	{
		return Vector3(m[3], m[7], m[11]);
	}

	void RotateX(float angle)
	{
		m[5] += cos(angle);
		m[6] += -sin(angle);
		m[9] += sin(angle);
		m[10] += -cos(angle);
	}
	void RotateY(float angle)
	{
		m[0] += cos(angle);
		m[2] += sin(angle);
		m[8] += -sin(angle);
		m[10] += cos(angle);
	}
	void RotateZ(float angle)
	{
		m[0] += cos(angle);
		m[1] += -sin(angle);
		m[4] += sin(angle);
		m[5] += cos(angle);
	}

	void Scale(const Vector3& v)
	{
		m[0] = v.x;
		m[5] = v.y;
		m[10] = v.z;
	}

	Matrix mul(const Matrix& matrix) const
	{
		Matrix ret;
		ret.m[0] = m[0] * matrix.m[0] + m[1] * matrix.m[4] + m[2] * matrix.m[8] + m[3] * matrix.m[12];
		ret.m[1] = m[0] * matrix.m[1] + m[1] * matrix.m[5] + m[2] * matrix.m[9] + m[3] * matrix.m[13];
		ret.m[2] = m[0] * matrix.m[2] + m[1] * matrix.m[6] + m[2] * matrix.m[10] + m[3] * matrix.m[14];
		ret.m[3] = m[0] * matrix.m[3] + m[1] * matrix.m[7] + m[2] * matrix.m[11] + m[3] * matrix.m[15];
		ret.m[4] = m[4] * matrix.m[0] + m[5] * matrix.m[4] + m[6] * matrix.m[8] + m[7] * matrix.m[12];
		ret.m[5] = m[4] * matrix.m[1] + m[5] * matrix.m[5] + m[6] * matrix.m[9] + m[7] * matrix.m[13];
		ret.m[6] = m[4] * matrix.m[2] + m[5] * matrix.m[6] + m[6] * matrix.m[10] + m[7] * matrix.m[14];
		ret.m[7] = m[4] * matrix.m[3] + m[5] * matrix.m[7] + m[6] * matrix.m[11] + m[7] * matrix.m[15];
		ret.m[8] = m[8] * matrix.m[0] + m[9] * matrix.m[4] + m[10] * matrix.m[8] + m[11] * matrix.m[12];
		ret.m[9] = m[8] * matrix.m[1] + m[9] * matrix.m[5] + m[10] * matrix.m[9] + m[11] * matrix.m[13];
		ret.m[10] = m[8] * matrix.m[2] + m[9] * matrix.m[6] + m[10] * matrix.m[10] + m[11] * matrix.m[14];
		ret.m[11] = m[8] * matrix.m[3] + m[9] * matrix.m[7] + m[10] * matrix.m[11] + m[11] * matrix.m[15];
		ret.m[12] = m[12] * matrix.m[0] + m[13] * matrix.m[4] + m[14] * matrix.m[8] + m[15] * matrix.m[12];
		ret.m[13] = m[12] * matrix.m[1] + m[13] * matrix.m[5] + m[14] * matrix.m[9] + m[15] * matrix.m[13];
		ret.m[14] = m[12] * matrix.m[2] + m[13] * matrix.m[6] + m[14] * matrix.m[10] + m[15] * matrix.m[14];
		ret.m[15] = m[12] * matrix.m[3] + m[13] * matrix.m[7] + m[14] * matrix.m[11] + m[15] * matrix.m[15];
		return ret;
	}
	Vector4 Mul(const Vector4& v)
	{
		return Vector4(
			(v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3]),
			(v.x * m[4] + v.y * m[5] + v.z * m[6] + v.w * m[7]),
			(v.x * m[8] + v.y * m[9] + v.z * m[10] + v.w * m[11]), 
			(v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15])
		);
	}
	Vector3 MulPoint(const Vector3& v)
	{
		return Vector3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]) + m[3],
			(v.x * m[4] + v.y * m[5] + v.z * m[6]) + m[7],
			(v.x * m[8] + v.y * m[9] + v.z * m[10]) + m[11]
		);
	}
	Vector3 MulVec(const Vector3& v)
	{
		return Vector3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]),
			(v.x * m[4] + v.y * m[5] + v.z * m[6]),
			(v.x * m[8] + v.y * m[9] + v.z * m[10])
		);
	}

	Matrix invert()
	{
		Matrix inv;
		inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
		inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
		inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
		inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
		inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
		inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
		inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
		inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
		inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
		inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
		inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
		inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
		inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
		inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
		inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
		inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
		float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
		if (det == 0)
		{
			// Handle this case
			return Matrix();
		}
		det = 1.0 / det;
		for (int i = 0; i < 16; i++)
		{
			inv[i] = inv[i] * det;
		}
		return inv;
	}

	void Transpose(Matrix& mat)
	{
		a[0][0] = mat.a[0][0];
		a[0][1] = mat.a[1][0];
		a[0][2] = mat.a[2][0];
		a[0][3] = mat.a[3][0];

		a[1][0] = mat.a[0][1];
		a[1][1] = mat.a[1][1];
		a[1][2] = mat.a[2][1];
		a[1][3] = mat.a[3][1];

		a[2][0] = mat.a[0][2];
		a[2][1] = mat.a[1][2];
		a[2][2] = mat.a[2][2];
		a[2][3] = mat.a[3][2];

		a[3][0] = mat.a[0][3];
		a[3][1] = mat.a[1][3];
		a[3][2] = mat.a[2][3];
		a[3][3] = mat.a[3][3];
	}

	float& operator[](int index)
	{
		return m[index];
	}
	Matrix operator*(const Matrix& matrix)
	{
		return mul(matrix);
	}
};

class Quaternion
{
public:
	union
	{
		float q[4];
		struct
		{
			float a, b, c, d;
		};
	};

	Quaternion()
	{
		a = b = c = 0.0f;
		d = 1.0f;
	}
	Quaternion(float _a, float _b, float _c, float _d)
	{
		a = _a;
		b = _b;
		c = _c;
		d = _d;
	}
	Quaternion(Vector3& vector, float angle)
	{
		float s = sinf(angle / 2.0f);
		Vector3 vectorNormalized = vector.Normalized();

		a = vectorNormalized.x * s;
		b = vectorNormalized.y * s;
		c = vectorNormalized.z * s;
		d = cosf(angle / 2.0f);
	}

	float MagnitudeSquared() const
	{
		return (a * a) + (b * b) + (c * c) + (d * d);
	}

	float Magnitude() const
	{
		return sqrtf(MagnitudeSquared());
	}

	Matrix ToMatrix() const
	{
		float aa = a * a, ab = a * b, ac = a * c;
		float bb = b * b, bc = b * c, cc = c * c;
		float da = d * a, db = d * b, dc = d * c;

		Matrix m;
		m[0] = 1 - 2 * (bb + cc);
		m[1] = 2 * (ab - dc);
		m[2] = 2 * (ac + db);
		m[3] = 0;
		m[4] = 2 * (ab + dc);
		m[5] = 1 - 2 * (aa + cc);
		m[6] = 2 * (bc - da);
		m[7] = 0;
		m[8] = 2 * (ac - db);
		m[9] = 2 * (bc + da);
		m[10] = 1 - 2 * (aa + bb);
		m[11] = 0;
		m[12] = 0;
		m[13] = 0;
		m[14] = 0;
		m[15] = 1;

		return m;
	}

	float Dot(const Quaternion& quaternion) const
	{
		return d * quaternion.d + a * quaternion.a + b * quaternion.b + c * quaternion.c;
	}

	Quaternion operator+(const Quaternion& quaternion) const
	{
		return Quaternion(a + quaternion.a, b + quaternion.b, c + quaternion.c, d + quaternion.d);
	}
	Quaternion operator-(const Quaternion& quaternion) const
	{
		return Quaternion(a - quaternion.a, b - quaternion.b, c - quaternion.c, d - quaternion.d);
	}
	Quaternion operator*(const Quaternion& quaternion) const
	{
		return Quaternion(
			a * quaternion.d + d * quaternion.a + b * quaternion.c - c * quaternion.b,
			b * quaternion.d + d * quaternion.b + c * quaternion.a - a * quaternion.c,
			c * quaternion.d + d * quaternion.c + a * quaternion.b - b * quaternion.a,
			d * quaternion.d - a * quaternion.a - b * quaternion.b - c * quaternion.c);
	}
	Quaternion operator*(float value) const
	{
		return Quaternion(a * value, b * value, c * value, d * value);
	}
};

float Dot(const Quaternion& a, const Quaternion& b)
{
	return a.a * b.a + a.b * b.b + a.c * b.c + a.d * b.d;
}

Quaternion Slerp(Quaternion from, Quaternion to, float time)
{
	float dot = Dot(from, to);

	if (dot < 0.0f)
	{
		to = to * -1.0f;
		dot = -dot;
	}

	dot = max(-1.0f, min(1.0f, dot));
	if (dot > 0.9995f)
	{
		Quaternion result = from * (1.0f - time) + to * time;

		float length = result.Magnitude();

		if (length > 0.0f)
		{
			result = result * (1.0f / length);
		}

		return result;
	}

	float angle = cosf(dot);
	float sin = sinf(angle);

	return from * (sinf(angle * (1.0f - time)) / sin) + to * (sinf(angle * time) / sin);
}