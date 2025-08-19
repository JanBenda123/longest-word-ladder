#pragma once
#include "types.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>


class InputReader
{
	std::filesystem::path& filepath_;
public:
	InputReader(const std::filesystem::path& filepath);
	~InputReader();
	std::vector<Word> Read();

};

