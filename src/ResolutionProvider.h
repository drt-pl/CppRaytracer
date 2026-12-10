#pragma once


#include <vector>


struct Resolution
{
	size_t width = 0;
	size_t height = 0;
};


class ResolutionProvider
{
public:
	ResolutionProvider()
	{
		m_resolutions = {
			{1000, 1000},
			{900, 900},
			{800, 800},
			{700, 700},
			{600, 600},
			{500, 500},
			{400, 400},
			{300, 300},
			{200, 200},
			{100, 100},
		};

		m_resolutions_imgui_list_string =
			"1000 x 1000\0"
			"900 x 900\0"
			"800 x 800\0"
			"700 x 700\0"
			"600 x 600\0"
			"500 x 500\0"
			"400 x 400\0"
			"300 x 300\0"
			"200 x 200\0"
			"100 x 100\0"
			"\0";
	}
	int get_default_resolution_index() const
	{
		return 0;
	}
	Resolution get_resolution(int index) const
	{
		return m_resolutions[index];
	}
	const char* get_imgui_list_string() const
	{
		return m_resolutions_imgui_list_string;
	}
private:
	std::vector<Resolution> m_resolutions;
	const char* m_resolutions_imgui_list_string;
};

