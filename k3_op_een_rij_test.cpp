// The test of each requirement of K3-Op-Een-Rij, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <array>
#include <cstdlib>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QStackedWidget>

#include "connectthreegame.h"
#include "qtk3opeenrijboardwidget.h"
#include "qtk3opeenrijmainwindow.h"
#include "qtk3opeenrijresources.h"
#include "qtk3opeenrijselectplayerwidget.h"

using namespace ribi;
using namespace ribi::koer;

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("k3_op_een_rij_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "k3_op_een_rij_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

const std::bitset<3> all_humans("111");
const std::bitset<3> all_computers("000");

const std::vector<QString> singers{
  "David", "Hanne", "Josje", "Julia", "Karen", "Kathleen", "Klaasje", "Kristel", "Marthe", "Matt", "Tyler"
};

/// The moves after which the first player has won
const std::vector<con3::Move> winning_moves{{0, 0}, {0, 1}, {0, 2}, {1, 0}, {1, 1}, {1, 2}, {2, 0}};

/// Do these moves, in which the players take turns
void do_moves(con3::Game& game, const std::vector<con3::Move>& moves)
{
  for (const con3::Move& move: moves) game.DoMove(move);
}

QPushButton * FindButton(const QWidget& w, const QString& text)
{
  for (QPushButton * const b: w.findChildren<QPushButton *>())
  {
    if (b->text() == text && b->isVisible()) return b;
  }
  return nullptr;
}

void click_button(const QWidget& w, const QString& text)
{
  QPushButton * const button{FindButton(w, text)};
  if (!button) throw std::runtime_error("No button " + text.toStdString());
  button->click();
}

/// Click on a square of the board
void click(QtK3OpEenRijBoardWidget& board, const int x, const int y)
{
  QTest::mouseClick(&board, Qt::LeftButton, {}, board.GetSquareCenter(x, y));
}

/// Click on a singer (column 0) or a computer (column 1) in the menu
void click_menu(const QWidget& w, const int column, const int row)
{
  QTest::mouseClick(w.findChild<QtK3OpEenRijSelectPlayerWidget *>(), Qt::LeftButton, {}, QPoint((column * 50) + 25, (row * 50) + 25));
}

/// All visible text
QString get_all_text(const QWidget& w)
{
  QString text;
  for (const QLabel * const label: w.findChildren<QLabel *>())
  {
    if (label->isVisible()) text += label->text() + "\n";
  }
  return text;
}

/// The names of the visible pictures of the singers, such as "HanneGrey"
QStringList get_pictures(const QWidget& w)
{
  QStringList names;
  for (const QLabel * const label: w.findChildren<QLabel *>())
  {
    if (!label->isVisible() || label->pixmap().isNull()) continue;
    for (const QString& singer: singers)
    {
      for (const QString& name: { singer, singer + "Grey" })
      {
        const QPixmap picture(":/images/K3OpEenRij" + name + ".png");
        if (label->pixmap().toImage() == picture.toImage()) names << name;
      }
    }
  }
  return names;
}

} // namespace

class k3_op_een_rij_test : public QObject
{
  Q_OBJECT

private slots:

  void computer_games_end()
  {
    std::srand(42);
    for (int i = 0; i != 1000; ++i)
    {
      const int n_cols{1 + (i % 15)};
      const int n_rows{1 + ((i / 15) % 8)};
      con3::Game g(n_cols, n_rows);
      int n_moves = 0;
      while (g.GetWinner() == con3::Winner::no_winner)
      {
        g.DoMove(g.SuggestMove(std::bitset<3>(i % 8)));
        ++n_moves;
        QVERIFY(n_moves <= n_cols * n_rows);
      }
      std::ostringstream s;
      s << g;
      QCOMPARE(s.str().size(), static_cast<std::size_t>((n_cols + 1) * n_rows));
    }
  }

  void blondes_cycle_via_julia()
  {
    using koer::BlondeGirl;
    QCOMPARE(koer::GetNext(BlondeGirl::klaasje), BlondeGirl::julia);
    QCOMPARE(koer::GetNext(BlondeGirl::julia), BlondeGirl::matt);
    QCOMPARE(koer::ToStr(BlondeGirl::julia), std::string("Julia"));
    //All blondes have their pictures
    BlondeGirl girl = BlondeGirl::kathleen;
    for (int i = 0; i != 5; ++i)
    {
      QVERIFY(!QPixmap(koer::QtK3OpEenRijResources::GetPlayerFilename(true, girl)).isNull());
      QVERIFY(!QPixmap(koer::QtK3OpEenRijResources::GetPlayerFilename(false, girl)).isNull());
      girl = koer::GetNext(girl);
    }
    QCOMPARE(girl, BlondeGirl::kathleen);
  }

  void humans_can_play_a_draw()
  {
    koer::QtK3OpEenRijMainWindow w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));
    koer::QtK3OpEenRijSelectPlayerWidget * const select
      = w.findChild<koer::QtK3OpEenRijSelectPlayerWidget *>();
    QCOMPARE(select->GetIsPlayerHuman(), std::bitset<3>(0b111));
    QTest::mouseClick(FindButton(w, "&Begin spel"), Qt::LeftButton);
    koer::QtK3OpEenRijBoardWidget * const board = w.findChild<koer::QtK3OpEenRijBoardWidget *>();
    QVERIFY(board);
    //Player (x + y / 2) % 3 gets square (x, y): this never gives three in a row
    std::array<std::vector<QPoint>, 3> squares;
    for (int x = 0; x != 15; ++x)
    {
      for (int y = 0; y != 8; ++y)
      {
        squares[(x + (y / 2)) % 3].push_back(QPoint(x, y));
      }
    }
    for (int i = 0; i != 40; ++i)
    {
      for (int player = 0; player != 3; ++player)
      {
        const QPoint p{squares[player][i]};
        QTest::mouseClick(board, Qt::LeftButton, {}, board->GetSquareCenter(p.x(), p.y()));
      }
    }
    bool found_draw{false};
    for (QLabel * const label: w.findChildren<QLabel *>())
    {
      if (label->text() == "Gelijkspel") found_draw = true;
    }
    QVERIFY(found_draw);
  }

  void names_are_known()
  {
    using namespace koer;
    QCOMPARE(GetNext(RedHairedGirl::karen), RedHairedGirl::hanne);
    QCOMPARE(GetNext(BlackHairedGirl::kristel), BlackHairedGirl::marthe);
    QCOMPARE(GetNext(BlackHairedGirl::marthe), BlackHairedGirl::david);
    QCOMPARE(GetNext(RedHairedGirl::tyler), RedHairedGirl::karen);
    QCOMPARE(GetNext(BlackHairedGirl::david), BlackHairedGirl::kristel);
    QCOMPARE(GetNext(BlondeGirl::matt), BlondeGirl::kathleen);
    QCOMPARE(ToStr(RedHairedGirl::karen), std::string("Karen"));
    QCOMPARE(ToStr(RedHairedGirl::hanne), std::string("Hanne"));
    QCOMPARE(ToStr(RedHairedGirl::tyler), std::string("Tyler"));
    QCOMPARE(ToStr(BlackHairedGirl::kristel), std::string("Kristel"));
    QCOMPARE(ToStr(BlackHairedGirl::marthe), std::string("Marthe"));
    QCOMPARE(ToStr(BlackHairedGirl::david), std::string("David"));
    QCOMPARE(ToStr(BlondeGirl::kathleen), std::string("Kathleen"));
    QCOMPARE(ToStr(BlondeGirl::josje), std::string("Josje"));
    QCOMPARE(ToStr(BlondeGirl::klaasje), std::string("Klaasje"));
    QCOMPARE(ToStr(BlondeGirl::matt), std::string("Matt"));
    QVERIFY(!QPixmap(QtK3OpEenRijResources::GetIconFilename()).isNull());
  }

  void three_in_a_row_wins()
  {
    con3::Game g(5, 5);
    //Player 1 plays (0,0), (1,0), (2,0), the others play in row 4
    g.DoMove({0, 0}); g.DoMove({0, 4}); g.DoMove({4, 4});
    g.DoMove({1, 0}); g.DoMove({1, 4}); g.DoMove({3, 4});
    QCOMPARE(g.GetWinner(), con3::Winner::no_winner);
    g.DoMove({2, 0});
    QCOMPARE(g.GetWinner(), con3::Winner::player1);
  }

  void play_full_game_via_ui()
  {
    koer::QtK3OpEenRijMainWindow w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));

    QStackedWidget * const stack = w.findChild<QStackedWidget *>();
    QVERIFY(stack);
    QWidget * const menu_page = stack->currentWidget();

    //Instructions and back
    QTest::mouseClick(FindButton(w, "&Handleiding"), Qt::LeftButton);
    QVERIFY(stack->currentWidget() != menu_page);
    QTest::mouseClick(FindButton(w, "&Terug"), Qt::LeftButton);
    QCOMPARE(stack->currentWidget(), menu_page);

    //About and back
    QTest::mouseClick(FindButton(w, "&Over"), Qt::LeftButton);
    QTest::mouseClick(FindButton(w, "&Terug"), Qt::LeftButton);
    QCOMPARE(stack->currentWidget(), menu_page);

    //Let one human play first, to test clicking the board
    koer::QtK3OpEenRijSelectPlayerWidget * const select
      = w.findChild<koer::QtK3OpEenRijSelectPlayerWidget *>();
    QVERIFY(select);
    //The current band is the initial choice
    QCOMPARE(select->GetRed(), koer::RedHairedGirl::hanne);
    QCOMPARE(select->GetBlack(), koer::BlackHairedGirl::marthe);
    QCOMPARE(select->GetBlond(), koer::BlondeGirl::julia);
    QTest::mouseClick(select, Qt::LeftButton, {}, QPoint(75, 75)); //Black: computer
    QTest::mouseClick(select, Qt::LeftButton, {}, QPoint(75, 125)); //Blond: computer
    QTest::mouseClick(select, Qt::LeftButton, {}, QPoint(25, 25)); //Red: next girl
    QCOMPARE(select->GetIsPlayerHuman(), std::bitset<3>(0b001));
    QCOMPARE(select->GetRed(), koer::RedHairedGirl::tyler);
    QCOMPARE(select->GetBlond(), koer::BlondeGirl::julia);

    QTest::mouseClick(FindButton(w, "&Begin spel"), Qt::LeftButton);
    koer::QtK3OpEenRijBoardWidget * board = w.findChild<koer::QtK3OpEenRijBoardWidget *>();
    QVERIFY(board);
    QVERIFY(!board->IsComputerTurn());
    QTest::mouseClick(board, Qt::LeftButton, {}, board->GetSquareCenter(0, 0));
    QCOMPARE(board->GetGame().GetSquare(0, 0), con3::Square::player1);
    //The two computers move
    QTRY_VERIFY_WITH_TIMEOUT(!board->IsComputerTurn(), 2000);

    //The board scales to the window size, e.g. a small web page
    for (const QSize& size: { QSize(360, 234), QSize(976, 635), QSize(800, 520) })
    {
      w.resize(size);
      QTest::qWait(50);
      QVERIFY(board->x() + board->GetSquareCenter(14, 7).x() < w.width());
      QVERIFY(board->y() + board->GetSquareCenter(14, 7).y() < w.height());
    }
    QTest::mouseClick(board, Qt::LeftButton, {}, board->GetSquareCenter(14, 7));
    QCOMPARE(board->GetGame().GetSquare(14, 7), con3::Square::player1);
    QTRY_VERIFY_WITH_TIMEOUT(!board->IsComputerTurn(), 2000);

    //Stop, then let the computers play a whole game
    QTest::mouseClick(FindButton(w, "&Stoppen"), Qt::LeftButton);
    QCOMPARE(stack->currentWidget(), menu_page);
    QTest::mouseClick(select, Qt::LeftButton, {}, QPoint(75, 25)); //Red: computer
    QCOMPARE(select->GetIsPlayerHuman(), std::bitset<3>(0b000));
    QTest::mouseClick(FindButton(w, "&Begin spel"), Qt::LeftButton);
    QTRY_VERIFY_WITH_TIMEOUT(FindButton(w, "&OK") != nullptr, 30000);
    QTest::mouseClick(FindButton(w, "&OK"), Qt::LeftButton);
    QCOMPARE(stack->currentWidget(), menu_page);
  }

  void computer_starts_next_to_the_others()
  {
    std::srand(42);
    con3::Game game;
    game.DoMove({5, 5});
    // The second player is next to the human that is not the next player
    const con3::Move move{game.SuggestMove(std::bitset<3>("001"))};
    QCOMPARE(std::abs(move.x - 5) + std::abs(move.y - 5), 1);
  }

  void computer_likes_diagonals()
  {
    std::srand(42);
    con3::Game game;
    do_moves(game, {{5, 5}, {12, 0}, {14, 7}, {6, 6}, {0, 7}, {10, 2}});
    const con3::Move move{game.SuggestMove(all_humans)};
    QVERIFY((move.x == 5 && move.y == 6) || (move.x == 6 && move.y == 5));
  }

  void big_window_keeps_its_size()
  {
    QtK3OpEenRijMainWindow w;
    for (const Qt::WindowState state: { Qt::WindowMaximized, Qt::WindowFullScreen })
    {
      w.show();
      w.setWindowState(state);
      const QSize size{w.size()};
      click_button(w, "&Over");
      QCOMPARE(w.size(), size);
      click_button(w, "&Terug");
    }
  }

  void clicks_outside_of_the_squares_do_nothing()
  {
    QtK3OpEenRijBoardWidget board({}, all_humans, 15, 8);
    board.resize(770, 500);
    for (const QPoint p: { QPoint(1, 250), QPoint(300, 1), QPoint(768, 250), QPoint(300, 498) }) QTest::mouseClick(&board, Qt::LeftButton, {}, p);
    QCOMPARE(board.GetGame().GetActivePlayer(), con3::Player::player1);
    QtK3OpEenRijSelectPlayerWidget select;
    // Moving the mouse out of the widget while pressing it
    for (const QPoint p: { QPoint(-60, 10), QPoint(110, 10), QPoint(10, -60), QPoint(10, 160) }) QTest::mouseClick(&select, Qt::LeftButton, {}, p);
    QCOMPARE(select.GetRed(), RedHairedGirl::hanne);
    QCOMPARE(select.GetIsPlayerHuman(), all_humans);
  }

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/k3_op_een_rij/(blob/main/k3_op_een_rij_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: K3-Op-Een-Rij is a K3-themed tic-tac-toe-like game for one, two or three players
  void game_is_tic_tac_toe_like()
  {
    QVERIFY(read("docs/README.md").contains("K3-Op-Een-Rij is a K3-themed tic-tac-toe-like game\nfor one, two or three players"));
  }

  /// Tests R2.2: The goal is to get three in a row, horizontally or vertically. Diagonally does not count
  void goal_is_three_in_a_row()
  {
    con3::Game horizontal;
    do_moves(horizontal, {{3, 3}, {0, 0}, {0, 2}, {4, 3}, {0, 6}, {8, 0}, {5, 3}});
    QCOMPARE(horizontal.GetWinner(), con3::Winner::player1);
    con3::Game vertical;
    do_moves(vertical, {{3, 3}, {0, 0}, {0, 2}, {3, 5}, {0, 6}, {8, 0}, {3, 4}});
    QCOMPARE(vertical.GetWinner(), con3::Winner::player1);
    con3::Game diagonal;
    do_moves(diagonal, {{3, 3}, {0, 0}, {0, 2}, {4, 4}, {0, 6}, {8, 0}, {5, 5}});
    QCOMPARE(diagonal.GetWinner(), con3::Winner::no_winner);
  }

  /// Tests R2.3: The game is played by clicking with the mouse
  void game_is_played_by_clicking()
  {
    QtK3OpEenRijBoardWidget board({}, all_humans, 15, 8);
    for (const Qt::Key key: { Qt::Key_Space, Qt::Key_Return }) QTest::keyClick(&board, key);
    QCOMPARE(board.GetGame().GetActivePlayer(), con3::Player::player1);
    click(board, 14, 7);
    QCOMPARE(board.GetGame().GetSquare(14, 7), con3::Square::player1);
  }

  /// Tests R2.5: The game is a tribute to the Flemish girl band K3 and is designed for its typical audience
  void game_is_a_tribute()
  {
    const QString about{read("docs/about.md")};
    QVERIFY(about.contains("a tribute to the Flemish girl band K3"));
    QVERIFY(about.contains("designed for this band's typical audience"));
  }

  /// Tests R2.6: The game is free
  void game_is_free()
  {
    QVERIFY(read("docs/README.md").contains("The game is free"));
    QtK3OpEenRijMainWindow w;
    w.show();
    click_button(w, "&Over");
    QVERIFY(get_all_text(w).contains("Het spel is gratis"));
  }

  /// Tests R3.1: The game starts with an empty board of 15 x 8 squares
  void game_starts_with_an_empty_board()
  {
    QtK3OpEenRijMainWindow w;
    w.show();
    click_button(w, "&Begin spel");
    const con3::Game& game{w.findChild<QtK3OpEenRijBoardWidget *>()->GetGame()};
    QCOMPARE(game.GetCols(), 15);
    QCOMPARE(game.GetRows(), 8);
    for (int y = 0; y != 8; ++y)
    {
      for (int x = 0; x != 15; ++x) QCOMPARE(game.GetSquare(x, y), con3::Square::empty);
    }
  }

  /// Tests R3.2: The players take turns: first the red-haired singer, then the black-haired, then the blonde
  void players_take_turns()
  {
    // The order of the pictures is that of the players
    const auto names = QtK3OpEenRijResources::GetPlayerFilenames(true, BlackHairedGirl::kristel, BlondeGirl::kathleen, RedHairedGirl::karen);
    QVERIFY(names[0].contains("Karen") && names[1].contains("Kristel") && names[2].contains("Kathleen"));
    QtK3OpEenRijBoardWidget board(names, all_humans, 15, 8);
    const std::array<con3::Square, 3> squares{con3::Square::player1, con3::Square::player2, con3::Square::player3};
    for (int i = 0; i != 9; ++i)
    {
      QCOMPARE(con3::PlayerToIndex(board.GetGame().GetActivePlayer()), i % 3);
      click(board, i, i % 2);
      QCOMPARE(board.GetGame().GetSquare(i, i % 2), squares[i % 3]);
    }
  }

  /// Tests R3.3: A square that has a singer cannot be used again
  void square_can_be_used_once()
  {
    QtK3OpEenRijBoardWidget board({}, all_humans, 15, 8);
    QSignalSpy spy(&board, &QtK3OpEenRijBoardWidget::moveDone);
    click(board, 1, 2);
    click(board, 1, 2);
    QCOMPARE(spy.count(), 1);
    QCOMPARE(board.GetGame().GetSquare(1, 2), con3::Square::player1);
    QCOMPARE(board.GetGame().GetActivePlayer(), con3::Player::player2);
  }

  /// Tests R3.4: A player that gets three in a row wins, which ends the game
  void three_in_a_row_ends_the_game()
  {
    // Computers do no move anymore
    QtK3OpEenRijBoardWidget board({}, all_computers, 15, 8);
    while (board.GetGame().GetWinner() == con3::Winner::no_winner) board.DoComputerMove();
    QSignalSpy spy(&board, &QtK3OpEenRijBoardWidget::moveDone);
    board.DoComputerMove();
    QCOMPARE(spy.count(), 0);
    // Nor does a human
    QtK3OpEenRijBoardWidget humans({}, all_humans, 15, 8);
    for (const con3::Move& move: winning_moves)
    {
      QCOMPARE(humans.GetGame().GetWinner(), con3::Winner::no_winner);
      click(humans, move.x, move.y);
    }
    QCOMPARE(humans.GetGame().GetWinner(), con3::Winner::player1);
    click(humans, 10, 5);
    QCOMPARE(humans.GetGame().GetSquare(10, 5), con3::Square::empty);
  }

  /// Tests R3.5: The game ends in a draw when the board is full and nobody has three in a row
  void full_board_is_a_draw()
  {
    con3::Game game(2, 2);
    do_moves(game, {{0, 0}, {0, 1}, {1, 0}});
    QCOMPARE(game.GetWinner(), con3::Winner::no_winner);
    game.DoMove({1, 1});
    QCOMPARE(game.GetWinner(), con3::Winner::draw);
  }

  /// Tests R3.6: Each of the three singers can be played by a human or by a computer
  void singers_are_human_or_computer()
  {
    for (int i = 0; i != 8; ++i)
    {
      const std::bitset<3> is_human(i);
      QtK3OpEenRijMainWindow w;
      w.show();
      for (int row = 0; row != 3; ++row) if (!is_human[row]) click_menu(w, 1, row);
      QCOMPARE(w.findChild<QtK3OpEenRijSelectPlayerWidget *>()->GetIsPlayerHuman(), is_human);
      click_button(w, "&Begin spel");
      const auto board = w.findChild<QtK3OpEenRijBoardWidget *>();
      for (int player = 0; player != 3; ++player)
      {
        QCOMPARE(board->IsComputerTurn(), !is_human[player]);
        // A human cannot do the move of a computer
        click(*board, player * 2, player);
        QCOMPARE(board->GetGame().GetSquare(player * 2, player) != con3::Square::empty, is_human[player]);
        if (!is_human[player]) QTRY_VERIFY(con3::PlayerToIndex(board->GetGame().GetActivePlayer()) != player);
      }
    }
  }

  /// Tests R3.7: A computer wins when it can. Else, it prevents another player from winning
  void computer_plays_well()
  {
    // All players have two in a row, it is the turn of the first player
    con3::Game game;
    do_moves(game, {{0, 0}, {0, 2}, {0, 4}, {1, 0}, {1, 2}, {1, 4}});
    const con3::Move move{game.SuggestMove(all_humans)};
    QCOMPARE(move.x, 2);
    QCOMPARE(move.y, 0);
    // When the first player cannot win, it prevents the next player from winning
    con3::Game two;
    do_moves(two, {{0, 0}, {0, 2}, {0, 4}, {10, 7}, {1, 2}, {1, 4}});
    QCOMPARE(two.SuggestMove(all_humans).y, 2);
    QCOMPARE(two.SuggestMove(all_computers).y, 2);
    // Except when the last player is the only human
    QCOMPARE(two.SuggestMove(std::bitset<3>("100")).y, 4);
    // Also when there is a gap, and at the bottom of the board
    con3::Game gap;
    do_moves(gap, {{0, 0}, {5, 5}, {0, 4}, {10, 7}, {5, 7}, {12, 4}});
    QCOMPARE(gap.SuggestMove(all_humans).x, 5);
    QCOMPARE(gap.SuggestMove(all_humans).y, 6);
  }

  /// Tests R3.8: Computers play a different game each time
  void computers_play_different_games()
  {
    const auto play = [](const unsigned int seed)
    {
      std::srand(seed);
      con3::Game game;
      while (game.GetWinner() == con3::Winner::no_winner) game.DoMove(game.SuggestMove(all_computers));
      std::ostringstream s;
      s << game;
      return s.str();
    };
    std::set<std::string> games;
    for (unsigned int seed = 0; seed != 10; ++seed) games.insert(play(seed));
    QVERIFY(games.size() > 5);
    // The seed is the time
    QVERIFY(read("qtmain.cpp").contains("std::srand(static_cast<unsigned int>(std::time(nullptr)));"));
  }

  /// Tests R4.1: The game starts with a menu that has the buttons 'Begin spel', 'Handleiding', 'Over' and 'Stoppen'
  void game_starts_with_a_menu()
  {
    QtK3OpEenRijMainWindow w;
    w.show();
    QStringList buttons;
    for (const QPushButton * const button: w.findChildren<QPushButton *>())
    {
      if (button->isVisible()) buttons << button->text().remove('&');
    }
    QCOMPARE(buttons, QStringList({ "Begin spel", "Handleiding", "Over", "Stoppen" }));
    click_button(w, "&Stoppen");
    QVERIFY(!w.isVisible());
  }

  /// Tests R4.2: Clicking on a singer picks the next singer with the same hair color. The game starts with the current members of K3
  void singers_can_be_picked()
  {
    QtK3OpEenRijMainWindow w;
    w.show();
    const auto select = w.findChild<QtK3OpEenRijSelectPlayerWidget *>();
    QCOMPARE(select->GetRed(), RedHairedGirl::hanne);
    QCOMPARE(select->GetBlack(), BlackHairedGirl::marthe);
    QCOMPARE(select->GetBlond(), BlondeGirl::julia);
    std::set<std::string> names;
    for (int i = 0; i != 5; ++i)
    {
      names.insert({ToStr(select->GetRed()), ToStr(select->GetBlack()), ToStr(select->GetBlond())});
      for (int row = 0; row != 3; ++row) click_menu(w, 0, row);
    }
    // Letting a human play a singer again does not pick another one
    const RedHairedGirl red{select->GetRed()};
    click_menu(w, 1, 0);
    click_menu(w, 0, 0);
    QCOMPARE(select->GetRed(), red);
    // All singers can be picked
    QCOMPARE(names.size(), singers.size());
  }

  /// Tests R4.3: The game shows whose turn it is: the other singers are grey
  void game_shows_whose_turn_it_is()
  {
    QtK3OpEenRijMainWindow w;
    w.show();
    click_button(w, "&Begin spel");
    const std::array<QStringList, 3> expected{
      QStringList{"Hanne", "MartheGrey", "JuliaGrey"},
      QStringList{"HanneGrey", "Marthe", "JuliaGrey"},
      QStringList{"HanneGrey", "MartheGrey", "Julia"}
    };
    for (int turn = 0; turn != 4; ++turn)
    {
      QCOMPARE(get_pictures(w), expected[turn % 3]);
      click(*w.findChild<QtK3OpEenRijBoardWidget *>(), turn * 2, 0);
    }
  }

  /// Tests R4.4: The board scales to the size of the window
  void board_scales()
  {
    QtK3OpEenRijBoardWidget board({}, all_humans, 15, 8);
    for (const int size: { 20, 50, 70 })
    {
      board.resize(15 * size, 8 * size);
      QCOMPARE(board.GetSquareCenter(1, 0).x() - board.GetSquareCenter(0, 0).x(), size);
      QCOMPARE(board.GetSquareCenter(0, 1).y() - board.GetSquareCenter(0, 0).y(), size);
    }
  }

  /// Tests R4.5: At the end, the game shows who has won, or that it is a draw. After that, the menu is shown again
  void game_shows_who_has_won()
  {
    QtK3OpEenRijMainWindow w;
    w.show();
    click_button(w, "&Begin spel");
    for (const con3::Move& move: winning_moves) click(*w.findChild<QtK3OpEenRijBoardWidget *>(), move.x, move.y);
    QVERIFY(get_all_text(w).contains("Winnaar"));
    QCOMPARE(get_pictures(w), QStringList{"Hanne"});
    click_button(w, "&OK");
    QVERIFY(FindButton(w, "&Begin spel"));
  }

  /// Tests R4.6: 'Handleiding' shows what is three in a row and what is not
  void instructions_show_three_in_a_row()
  {
    QtK3OpEenRijMainWindow w;
    w.show();
    click_button(w, "&Handleiding");
    const QString text{get_all_text(w)};
    QCOMPARE(text.count("Goed"), 2);
    QCOMPARE(text.count("Fout"), 1);
    click_button(w, "&Terug");
    QVERIFY(FindButton(w, "&Begin spel"));
  }

  /// Tests R4.7: 'Over' shows the version of the game, its history and its license
  void about_shows_the_version()
  {
    QtK3OpEenRijMainWindow w;
    w.show();
    click_button(w, "&Over");
    const QString text{get_all_text(w)};
    const QString version{QtK3OpEenRijMainWindow::GetVersion()};
    QVERIFY(text.contains("K3-Op-Een-Rij " + version));
    QVERIFY(text.contains("version 3.0: initial"));
    QVERIFY(text.contains("version " + version));
    QVERIFY(text.contains("GPL 3.0"));
  }

  /// Tests R4.8: The game is in Dutch, as is K3
  void game_is_in_dutch()
  {
    QtK3OpEenRijMainWindow w;
    const std::set<QString> dutch{"&Begin spel", "&Handleiding", "&Over", "&Stoppen", "&Terug", "&OK"};
    for (const QPushButton * const button: w.findChildren<QPushButton *>())
    {
      QVERIFY2(dutch.count(button->text()) == 1, qPrintable(button->text()));
    }
  }

  /// Tests R4.9: The FAQ shows the name of each singer
  void faq_shows_the_names()
  {
    const QString faq{read("docs/faq.md")};
    for (const QString& singer: singers)
    {
      QVERIFY2(faq.contains(QRegularExpression(R"(!\[)" + singer + R"([^\]]*\]\(K3OpEenRij)" + singer + R"(\.png\) *\| )" + singer)), qPrintable(singer));
    }
  }

  /// Tests R4.10: The photos are used with care
  void photos_are_used_with_care()
  {
    const QString faq{read("docs/faq.md")};
    QVERIFY(faq.contains("## May these photos be used?"));
    for (const QString text: { "Studio 100", "never got a reply", "50 x 50 pixels", "The game is free" })
    {
      QVERIFY2(faq.contains(text), qPrintable(text));
    }
    // All photos are that small
    for (const QString folder: { "", "docs/" })
    {
      for (const QString& singer: singers)
      {
        const QImage photo{QImage::fromData(read_bytes(folder + "K3OpEenRij" + singer + ".png"))};
        QCOMPARE(photo.size(), QSize(50, 50));
      }
    }
    for (const QString& singer: singers) QCOMPARE(QImage(":/images/K3OpEenRij" + singer + "Grey.png").size(), QSize(50, 50));
  }

  /// Tests R4.11: The desktop version plays music, again and again. The browser version is silent
  void desktop_version_plays_music()
  {
    QVERIFY(QFile::exists(":/bubblegum-pop.m4a"));
    const QString code{read("qtmain.cpp")};
    QVERIFY(code.contains("music_player.setSource(QUrl(\"qrc:/bubblegum-pop.m4a\"));"));
    QVERIFY(code.contains("music_player.setLoops(QMediaPlayer::Infinite);"));
    QVERIFY(code.contains("music_player.play();"));
    QVERIFY(read("k3_op_een_rij.pro").contains("!wasm {\n  QT += multimedia"));
  }

  /// Tests R4.12: The music is AI generated, as the README describes
  void music_is_ai_generated()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("[`bubblegum-pop.m4a`](bubblegum-pop.m4a),\nis generated by Richèl Bilderbeek with Google Gemini"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/k3_op_een_rij>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/k3_op_een_rij\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("k3_op_een_rij.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: K3-Op-Een-Rij has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("k3_op_een_rij_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/k3_op_een_rij.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/k3-op-een-rij"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/k3_op_een_rij/k3_op_een_rij.deb"));
    QVERIFY(read("debian/control").contains("Package: k3-op-een-rij"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: k3_op_een_rij_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 k3_op_een_rij.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./k3_op_een_rij_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/k3_op_een_rij.css\""));
    const QString style{read("docs/stylesheets/k3_op_een_rij.css")};
    // The gradient is that of the game
    for (const QString color: { "#bbf", "#bfb", "#fbb", "#ED76AC" })
    {
      QVERIFY2(read("qtk3opeenrijmainwindow.cpp").contains(color), qPrintable(color));
      QVERIFY2(style.contains(color), qPrintable(color));
    }
    for (const QString singer: { "Hanne", "Marthe", "Julia" })
    {
      const QString sprite{"K3OpEenRij" + singer + ".png"};
      QVERIFY2(read("K3OpEenRij.qrc").contains(sprite), qPrintable(sprite));
      QVERIFY2(style.contains("../" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/" + sprite) == read_bytes(sprite), qPrintable(sprite));
    }
  }
};

QTEST_MAIN(k3_op_een_rij_test)
#include "k3_op_een_rij_test.moc"
