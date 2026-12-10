#pragma once


#include <cmath>


class Vector3D
{
public:
	Vector3D()
	:
	x(0.0f), y(0.0f), z(0.0f)
	{
	}

	Vector3D(float x_, float y_, float z_)
	:
	x(x_), y(y_), z(z_)
	{
	}

	Vector3D operator - () const
	{
		return Vector3D(-x, -y, -z);
	}

	Vector3D operator + (const Vector3D& other) const
	{
		return Vector3D(x + other.x, y + other.y, z + other.z);
	}

	Vector3D operator - (const Vector3D& other) const
	{
		return Vector3D(x - other.x, y - other.y, z - other.z);
	}

	Vector3D operator * (float value) const
	{
		return Vector3D(x * value, y * value, z * value);
	}

	Vector3D operator / (float value) const
	{
		return Vector3D(x / value, y / value, z / value);
	}

	float x;
	float y;
	float z;
};


inline Vector3D normalized(const Vector3D& v)
{
	const float squared_vector_length = (v.x * v.x) + (v.y * v.y) + (v.z * v.z);
	return v / std::sqrt(squared_vector_length);
}


inline float dot_product(const Vector3D& v1, const Vector3D& v2)
{
	return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
}


inline Vector3D cross_product(const Vector3D& v1, const Vector3D& v2)
{
	Vector3D result;
	result.x = (v1.y * v2.z) - (v1.z * v2.y);
	result.y = (v1.z * v2.x) - (v1.x * v2.z);
	result.z = (v1.x * v2.y) - (v1.y * v2.x);
	return result;
}

