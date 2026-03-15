#pragma once
#include "builder/CommonBuilder.hpp"

class ComplexBuilder : public CommonBuilder {
public:
	ComplexBuilder(float width, float height, float room_size);

	void create_rooms() override;
	void set_room_sides() override;
};