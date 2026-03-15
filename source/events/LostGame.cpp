#include "events/LostGame.hpp"

void LostGame::handle(GameContext& context) const{
	context.set_state(GameContext::LOST);
}