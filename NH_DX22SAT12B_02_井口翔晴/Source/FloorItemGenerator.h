#pragma once

#include <vector>
#include "DropItem.h"

class DungeonMap;

class FloorItemGenerator
{
public:
	static std::vector<DropRequest> Generate(
		const DungeonMap& map,
		int itemCount,
		unsigned int seed);

};

