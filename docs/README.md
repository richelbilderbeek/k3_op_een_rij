# K3-Op-Een-Rij

K3-Op-Een-Rij is a K3-themed tic-tac-toe-like game
for one, two or three players
and one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games).

![K3-Op-Een-Rij, version 10.2](screenshots/K3OpEenRij_10_2.png)

- [Play the game in your browser](play.md)
- [Play the game at itch.io](https://richelbilderbeek.itch.io/k3-op-een-rij)
- [Download the Windows version](https://richelbilderbeek.github.io/k3_op_een_rij/k3_op_een_rij_windows.zip): unzip it and run `k3_op_een_rij.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/k3_op_een_rij/k3_op_een_rij.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)
- [FAQ](faq.md)
- [About](about.md)
- [Building](build.md)
- [Contributing](CONTRIBUTING.md)

The game is free. It uses small photos of the singers of K3:
[the FAQ](faq.md#may-these-photos-be-used) describes why.

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/k3_op_een_rij/k3_op_een_rij.deb
sudo apt install ./k3_op_een_rij.deb
```

Then start K3-Op-Een-Rij from the menu, or run `k3_op_een_rij`.
To remove it again, run `sudo apt remove k3-op-een-rij`.
