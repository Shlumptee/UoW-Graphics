#pragma once

class Colour
{
public:
	/*union
	{
		float c[4];
		float r, g, b, a;
	};*/
	float r, g, b, a;

	Colour()
	{
		r = g = b = a = 0.0f;
	}
	Colour(float _colour)
	{
		r = g = b = _colour;
		a = 255.0f;
	}
	Colour(float _r, float _g, float _b, float _a = 0.0f)
	{
		r = _r;
		g = _g;
		b = _b;
		a = _a;
	}
	Colour(char _r, char _g, char _b, char _a = 0)
	{
		r = _r;
		g = _g;
		b = _b;
		a = _a;
	}

	Colour operator+(const Colour& colour) const
	{
		return { r + colour.r, g + colour.g, b + colour.b, a + colour.a };
	}
	Colour operator+(const float colour) const
	{
		return { r + colour, g + colour, b + colour, a };
	}

	Colour operator*(const Colour& colour) const
	{
		return { r * colour.r, g * colour.g, b * colour.b, a * colour.a };
	}
	Colour operator*(const float colour) const
	{
		return { r * colour, g * colour, b * colour, a };
	}

	Colour operator/(const float colour) const
	{
		return { r / colour, g / colour, b / colour, a };
	}
};