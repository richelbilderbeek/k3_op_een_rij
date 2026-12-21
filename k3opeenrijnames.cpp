#include "k3opeenrijnames.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

ribi::koer::BlackHairedGirl ribi::koer::GetNext(
  const BlackHairedGirl girl
) noexcept
{
  switch (girl)
  {
    case BlackHairedGirl::kristel: return BlackHairedGirl::marthe;
    case BlackHairedGirl::marthe: return BlackHairedGirl::david;
    default: break;
  }
  assert(girl == BlackHairedGirl::david);
  return BlackHairedGirl::kristel;
}

ribi::koer::BlondeGirl ribi::koer::GetNext(const BlondeGirl girl) noexcept
{
  switch (girl)
  {
    case BlondeGirl::kathleen: return BlondeGirl::josje;
    case BlondeGirl::josje: return BlondeGirl::klaasje;
    case BlondeGirl::klaasje: return BlondeGirl::julia;
    case BlondeGirl::julia: return BlondeGirl::matt;
    default: break;
  }
  assert(girl == BlondeGirl::matt);
  return BlondeGirl::kathleen;

}

ribi::koer::RedHairedGirl ribi::koer::GetNext(const RedHairedGirl girl) noexcept
{
  switch (girl)
  {
    case RedHairedGirl::karen: return RedHairedGirl::hanne;
    case RedHairedGirl::hanne: return RedHairedGirl::tyler;
    default: break;
  }
  assert(girl == RedHairedGirl::tyler);
  return RedHairedGirl::karen;
}

std::string ribi::koer::ToStr(const BlackHairedGirl girl) noexcept
{
  switch (girl)
  {
    case BlackHairedGirl::kristel: return "Kristel";
    case BlackHairedGirl::marthe: return "Marthe";
    default: break;
  }
  assert(girl == BlackHairedGirl::david);
  return "David";
}

std::string ribi::koer::ToStr(const BlondeGirl girl) noexcept
{
  switch (girl)
  {
    case BlondeGirl::kathleen: return "Kathleen";
    case BlondeGirl::josje: return "Josje";
    case BlondeGirl::klaasje: return "Klaasje";
    case BlondeGirl::julia: return "Julia";
    default: break;
  }
  assert(girl == BlondeGirl::matt);
  return "Matt";
}

std::string ribi::koer::ToStr(const RedHairedGirl girl) noexcept
{
  switch (girl)
  {
    case RedHairedGirl::karen: return "Karen";
    case RedHairedGirl::hanne: return "Hanne";
    default: break;
  }
  assert(girl == RedHairedGirl::tyler);
  return "Tyler";
}

