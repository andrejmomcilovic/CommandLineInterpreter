#pragma once
#include <sstream>
class Writer {
public:
	virtual ~Writer() = default;

	virtual void write(const std::string& text) = 0;
	template <typename T>
	Writer& operator << (const T& value) {
		std::ostringstream oss;
		oss << value;
		write(oss.str());
		return *this;
	}
};