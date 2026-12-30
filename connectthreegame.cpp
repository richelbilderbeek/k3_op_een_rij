#include "connectthreegame.h"

#include <cassert>
#include <cstdlib>
#include <functional>
#include <iostream>

ribi::con3::Game::Game(const int n_cols, const int n_rows)
  : m_area(n_cols, std::vector<Square>(n_rows, Square::empty)),
    m_player{Player::player1}
{
  assert(n_cols > 0);
  assert(n_rows > 0);
}

bool ribi::con3::Game::CanDoMove(const int x, const int y) const noexcept
{
  return IsSquare(x, y, Square::empty);
}

void ribi::con3::Game::DoMove(const Move& move) noexcept
{
  assert(CanDoMove(move.x, move.y));
  m_area[move.x][move.y] = PlayerToSquare(m_player);
  m_player = GetNextPlayer(m_player);
}

int ribi::con3::Game::GetCols() const noexcept
{
  return static_cast<int>(m_area.size());
}

int ribi::con3::Game::GetRows() const noexcept
{
  return static_cast<int>(m_area[0].size());
}

ribi::con3::Square ribi::con3::Game::GetSquare(const int x, const int y) const noexcept
{
  assert(x >= 0);
  assert(y >= 0);
  assert(x < GetCols());
  assert(y < GetRows());
  return m_area[x][y];
}

ribi::con3::Winner ribi::con3::Game::GetWinner() const noexcept
{
  bool is_full{true};
  for (int y = 0; y != GetRows(); ++y)
  {
    for (int x = 0; x != GetCols(); ++x)
    {
      if (GetSquare(x, y) == Square::empty)
      {
        is_full = false;
      }
      else if (IsThree(x, y, GetSquare(x, y)))
      {
        return SquareToWinner(GetSquare(x, y));
      }
    }
  }
  return is_full ? Winner::draw : Winner::no_winner;
}

bool ribi::con3::Game::IsAtDiagonal(const int x, const int y, const Square square) const noexcept
{
  const bool is_left{IsSquare(x - 1, y, square)};
  const bool is_right{IsSquare(x + 1, y, square)};
  const bool is_above{IsSquare(x, y - 1, square)};
  const bool is_below{IsSquare(x, y + 1, square)};
  return (is_left || is_right) && (is_above || is_below);
}

bool ribi::con3::Game::IsNextTo(const int x, const int y, const Square square) const noexcept
{
  return IsSquare(x - 1, y, square)
    || IsSquare(x + 1, y, square)
    || IsSquare(x, y - 1, square)
    || IsSquare(x, y + 1, square);
}

bool ribi::con3::Game::IsSquare(const int x, const int y, const Square square) const noexcept
{
  return x >= 0
    && y >= 0
    && x < GetCols()
    && y < GetRows()
    && m_area[x][y] == square;
}

bool ribi::con3::Game::IsThree(const int x, const int y, const Square square) const noexcept
{
  //Count the same symbols to the left, to the right, above and below
  const auto count = [this, x, y, square](const int dx, const int dy)
  {
    int n{0};
    while (IsSquare(x + ((n + 1) * dx), y + ((n + 1) * dy), square)) ++n;
    return n;
  };
  return count(-1, 0) + count(1, 0) >= 2
    || count(0, -1) + count(0, 1) >= 2;
}

ribi::con3::Move ribi::con3::Game::SuggestMove(const std::bitset<3>& is_player_human) const noexcept
{
  assert(GetWinner() == Winner::no_winner);

  const Player next{GetNextPlayer(m_player)};
  const Player last{GetNextPlayer(next)};
  const Square me{PlayerToSquare(m_player)};
  //The other players: humans come first, then the next player
  const bool is_last_first{is_player_human[PlayerToIndex(last)] && !is_player_human[PlayerToIndex(next)]};
  const Square first_other{PlayerToSquare(is_last_first ? last : next)};
  const Square second_other{PlayerToSquare(is_last_first ? next : last)};

  using is_good_move = std::function<bool(int, int)>;
  const std::vector<is_good_move> is_good_moves = {
    [this, me](const int x, const int y) { return IsThree(x, y, me); },
    [this, first_other](const int x, const int y) { return IsThree(x, y, first_other); },
    [this, second_other](const int x, const int y) { return IsThree(x, y, second_other); },
    [this, me](const int x, const int y) { return IsAtDiagonal(x, y, me); },
    [this, first_other](const int x, const int y) { return IsNextTo(x, y, first_other); },
    [this, second_other](const int x, const int y) { return IsNextTo(x, y, second_other); },
    [](const int, const int) { return true; }
  };

  //There always is a move, as the last one accepts all empty squares
  std::vector<Move> moves;
  for (auto i = is_good_moves.begin(); moves.empty(); ++i)
  {
    assert(i != is_good_moves.end());
    for (int y = 0; y != GetRows(); ++y)
    {
      for (int x = 0; x != GetCols(); ++x)
      {
        if (CanDoMove(x, y) && (*i)(x, y)) moves.push_back({x, y});
      }
    }
  }
  return moves[std::rand() % moves.size()];
}

std::ostream& ribi::con3::operator<<(std::ostream& os, const Game& game)
{
  for (int y = 0; y != game.GetRows(); ++y)
  {
    for (int x = 0; x != game.GetCols(); ++x)
    {
      os << ".123"[static_cast<int>(game.GetSquare(x, y))];
    }
    os << '\n';
  }
  return os;
}
