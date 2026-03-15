#pragma once
#include "builder/CommonBuilder.hpp"

class SimpleBuilder : public CommonBuilder {
public:
	SimpleBuilder(float width, float height, float room_size);

	void create_rooms() override;
	void set_room_sides() override;
};