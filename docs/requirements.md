<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of K3-Op-Een-Rij.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L415) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L423) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L432) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L441) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L455) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L468) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L477) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L487) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L502) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L527) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | K3-Op-Een-Rij is a K3-themed tic-tac-toe-like game for one, two or three players | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L553) |
| R2.2 | The goal of a player is to get three of the same singer in a row, horizontally or vertically. Diagonally does not count | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L559) |
| R2.3 | The game is played by clicking with the mouse | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L573) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/K3OpEenRij_10_2.png) |
| R2.5 | The game is a tribute to the Flemish girl band K3 and is designed for its typical audience | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L583) |
| R2.6 | The game is free | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L591) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | The game starts with an empty board of 15 x 8 squares | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L601) |
| R3.2 | The players take turns: first the red-haired singer, then the black-haired, then the blonde. In a turn, a player puts his/her singer on an empty square | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L616) |
| R3.3 | A square that has a singer cannot be used again | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L632) |
| R3.4 | A player that gets three in a row wins, which ends the game | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L644) |
| R3.5 | The game ends in a draw when the board is full and nobody has three in a row | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L665) |
| R3.6 | Each of the three singers can be played by a human or by a computer | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L675) |
| R3.7 | A computer wins when it can. Else, it prevents another player from winning in the next turn: humans first, then the next player | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L698) |
| R3.8 | Computers play a different game each time | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L721) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu that has the buttons 'Begin spel', 'Handleiding', 'Over' and 'Stoppen' | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L740), [2](screenshots/K3OpEenRijMenu_10_2.png) |
| R4.2 | In the menu, clicking on a singer picks the next singer with the same hair color. The game starts with the current members of K3 | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L755), [2](screenshots/K3OpEenRijMenu_10_2.png) |
| R4.3 | The game shows whose turn it is: the other singers are grey | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L779), [2](screenshots/K3OpEenRij_10_2.png) |
| R4.4 | The board scales to the size of the window | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L797) |
| R4.5 | At the end, the game shows who has won, or that it is a draw. After that, the menu is shown again | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L809), [2](screenshots/K3OpEenRijWinner_10_2.png) |
| R4.6 | 'Handleiding' shows what is three in a row and what is not | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L822) |
| R4.7 | 'Over' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L835) |
| R4.8 | The game is in Dutch, as is K3 | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L849) |
| R4.9 | The FAQ shows the name of each singer | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L860) |
| R4.10 | The photos are used with care: the creator has contacted Studio 100, the company behind K3, but never got a reply, the photos are too small (50 x 50 pixels) to be useful in other contexts, and the game is free. [The FAQ](faq.md#may-these-photos-be-used) describes this | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L870) |
| R4.11 | The desktop version plays music, again and again. The browser version is silent | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L891) |
| R4.12 | The music is AI generated, as the README describes | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L902), [2](https://github.com/richelbilderbeek/k3_op_een_rij/issues/16) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/k3_op_een_rij> | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L909) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L915) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L921) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L928) |
| R5.5 | K3-Op-Een-Rij has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L935) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L954) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L968) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L975) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L982) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/k3-op-een-rij) | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L989) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L995) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1002) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1010) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1017) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1023) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1029) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1035) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1041) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1047) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1053) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1064) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1072) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1079) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1086) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1094) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1101), [2](screenshots/K3OpEenRij_10_2.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/k3_op_een_rij/blob/main/k3_op_een_rij_test.cpp#L1118), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/k3_op_een_rij/issues/17) |

<!-- markdownlint-enable MD013 -->
