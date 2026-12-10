#pragma once


class Color
{
public:
	explicit Color(float r_ = 1.0f, float g_ = 1.0f, float b_ = 1.0f)
	:
	r(r_), g(g_), b(b_)
	{
	}

	Color operator * (float value) const
	{
		return Color(r * value, g * value, b * value);
	}

	Color operator * (const Color& other) const
	{
		return Color(r * other.r, g * other.g, b * other.b);
	}

	Color operator + (const Color& other) const
	{
		return Color(r + other.r, g + other.g, b + other.b);
	}

	float r;
	float g;
	float b;
};

