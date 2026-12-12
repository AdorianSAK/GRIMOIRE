#ifndef GRIMOIRE_CORE_ID_HPP
#define GRIMOIRE_CORE_ID_HPP

#include <array>
#include <cstdint>
#include <string>

namespace grimoire::core
{
	class Id
	{
	private:
		std::array<std::uint8_t, 16> bytes;

		explicit Id(const std::array<std::uint8_t, 16>& bytes);

	public:
		static Id generate();
		static Id fromString(const std::string& value);

		std::string toString() const;

		bool operator==(const Id& other) const;
		bool operator!=(const Id& other) const;
	};
}

#endif