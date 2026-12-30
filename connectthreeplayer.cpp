#include "connectthreeplayer.h"

#include <cassert>

//Each player has the same index in Player, Square and Winner:
//in Square and Winner, this is one higher
static_assert(static_cast<int>(ribi::con3::Square::player1) == static_cast<int>(ribi::con3::Player::player1) + 1);
static_assert(static_cast<int>(ribi::con3::Square::player3) == static_cast<int>(ribi::con3::Player::player3) + 1);
static_assert(static_cast<int>(ribi::con3::Winner::player1) == static_cast<int>(ribi::con3::Square::player1));
static_assert(static_cast<int>(ribi::con3::Winner::player3) == static_cast<int>(ribi::con3::Square::player3));

ribi::con3::Player ribi::con3::GetNextPlayer(const Player player) noexcept
{
  return static_cast<Player>((PlayerToIndex(player) + 1) % 3);
}

int ribi::con3::PlayerToIndex(const Player player) noexcept
{
  return static_cast<int>(player);
}

ribi::con3::Square ribi::con3::PlayerToSquare(const Player player) noexcept
{
  return static_cast<Square>(PlayerToIndex(player) + 1);
}

ribi::con3::Winner ribi::con3::SquareToWinner(const Square square) noexcept
{
  assert(square != Square::empty);
  return static_cast<Winner>(static_cast<int>(square));
}
