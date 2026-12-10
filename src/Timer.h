#pragma once


#include <chrono>


class Timer
{
public:
	Timer()
	:
	m_start_point(std::chrono::high_resolution_clock::now())
	{
	}
	double get_elapsed_milliseconds() const
	{
		auto duration = std::chrono::high_resolution_clock::now() - m_start_point;
		const long long microseconds = std::chrono::duration_cast<std::chrono::microseconds>(duration).count();
		const double milliseconds = static_cast<double>(microseconds) / 1000.0;
		return milliseconds;
	}
	void reset()
	{
		m_start_point = std::chrono::high_resolution_clock::now();
	}
private:
	std::chrono::time_point<std::chrono::high_resolution_clock> m_start_point;
};

