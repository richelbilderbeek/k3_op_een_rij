#ifndef CONNECTTHREEGAME_H
#define CONNECTTHREEGAME_H

#include <bitset>
#include <iosfwd>
#include <string>
#include <vector>

#include "connectthreemove.h"
#include "connectthreeplayer.h"
#include "connectthreesquare.h"
#include "connectthreewinner.h"

namespace ribi {
namespace con3 {

///The board and the rules of the game.
///Game does not know which players are human.
///Game can suggest a move, but for this it needs to know if the
///others are human or computer
class Game
{
public:
  explicit Game(const int n_cols = 16, const int n_rows = 8);

  bool CanDoMove(const int x, const int y) const noexcept;
  void DoMove(const Move& move) noexcept;
  Player GetActivePlayer() const noexcept { return m_player; }
  int GetCols() const noexcept;
  int GetRows() const noexcept;
  Square GetSquare(const int x, const int y) const noexcept;

  ///GetWinner returns the winner.
  ///Returns draw if the board is full without a winner
  ///Returns no_winner if there are still free squares
  Winner GetWinner() const noexcept;

  ///SuggestMove suggests a good move, for a game that has no winner yet.
  ///From best to worst, this is a move that:
  /// 1. wins the game
  /// 2. prevents another player from winning in his/her next move
  /// 3. is next to two of the player's own symbols that are on a diagonal,
  ///    so that there are more ways to win
  /// 4. is next to a symbol of another player
  /// 5. is possible
  ///If there are multiple players to prevent something from, humans come first,
  ///then the next player
  Move SuggestMove(const std::bitset<3>& is_player_human) const noexcept;

private:
  //X-Y-ordered 2D std::vector
  std::vector<std::vector<Square>> m_area;
  Player m_player;

  ///Has the square this content? False if there is no such square
  bool IsSquare(const int x, const int y, const Square square) const noexcept;

  ///Would this symbol at this place give three in a row?
  bool IsThree(const int x, const int y, const Square square) const noexcept;

  ///Is this next to (or below, or above) this symbol?
  bool IsNextTo(const int x, const int y, const Square square) const noexcept;

  ///Is this next to two of these symbols, which are on a diagonal?
  bool IsAtDiagonal(const int x, const int y, const Square square) const noexcept;
};

///Shows the board as text, with a dot for an empty square
///and the number of the player for the others
std::ostream& operator<<(std::ostream& os, const Game& game);

} //~namespace con3
} //~namespace ribi

#endif // CONNECTTHREEGAME_H
