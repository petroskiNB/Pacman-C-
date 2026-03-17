#pragma once
#include "builder/CommonBuilder.hpp"

class SimpleBuilder : public CommonBuilder {
public:
	SimpleBuilder(float width, float height, float room_size, float offsetX = 0, float offsetY = 0);

	void create_rooms() override;
	void set_room_sides() override;
};