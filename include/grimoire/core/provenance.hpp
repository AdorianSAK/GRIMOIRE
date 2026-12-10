#pragma once

#include "grimoire/core/id.hpp"

#include <chrono>
#include <string>

namespace grimoire::core
{
	struct Provenance
	{
		Id sourceId;
		Id sourceCollectionId;

		std::string sourceName;
		std::string sourceCollectionName;

		std::chrono::system_clock::time_point copiedAt;
	};
}