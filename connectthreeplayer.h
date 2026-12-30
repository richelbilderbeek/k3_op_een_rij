#ifndef CONNECTTHREEPLAYER_H
#define CONNECTTHREEPLAYER_H

#include "connectthreesquare.h"
#include "connectthreewinner.h"

namespace ribi {
namespace con3 {

enum class Player { player1, player2, player3 };

Player GetNextPlayer(const Player player) noexcept;

///The index of the player, from zero
int PlayerToIndex(const Player player) noexcept;

Square PlayerToSquare(const Player player) noexcept;

///The winner, if this square is part of three in a row. The square must not be empty
Winner SquareToWinner(const Square square) noexcept;

} //~namespace con3
} //~namespace ribi

#endif // CONNECTTHREEPLAYER_H
