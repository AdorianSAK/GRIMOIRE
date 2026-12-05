#include "grimoire/core/id.hpp"

#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <random>
#include <sstream>

namespace grimoire::core
{
	Id::Id(const std::array<std::uint8_t, 16>& bytes)
		: bytes(bytes)
	{}

	Id Id::generate()
	{
		std::random_device rd;
		std::seed_seq seed
		{
			rd(), rd(), rd(), rd(),
			rd(), rd(), rd(), rd()
		};

		std::mt19937 generator(seed);
		std::uniform_int_distribution<unsigned int> distribution(0, 255);

		std::array<std::uint8_t, 16> bytes;

		for(auto& byte : bytes)
			byte = static_cast<std::uint8_t>(distribution(generator));

		//	UUID Version 4
		bytes[6] = (bytes[6] & 0x0F) | 0x40;

		//	UUID Variant
		bytes[8] = (bytes[8] & 0x3F) | 0x80;

		return Id(bytes);
	}

	std::string Id::toString() const
	{
		std::ostringstream result;

		result << std::hex << std::setfill('0');

		for(std::size_t i = 0; i < bytes.size(); i ++)
		{
			result << std::setw(2)
				   << static_cast<unsigned int>(bytes[i]);

			if(i == 3 || i == 5 || i == 7 || i == 9)
				result << '-';
		}

		return result.str();
	}

	bool Id::operator==(const Id& other) const
	{
		return bytes == other.bytes;
	}

	bool Id::operator!=(const Id& other) const
	{
		return !(*this == other);
	}
}