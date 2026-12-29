if CheckGameFlag(300) == false then
  OnGameFlag(300)
elseif CheckGameFlag(301) == false then
  OnGameFlag(301)
elseif CheckGameFlag(302) == false then
  OnGameFlag(302)
else
  SetBgmVolume(0, 120)
  Fadeout(true, true, 0, 60)
  WaitTime(0.5)
  dir = GetUnitDir(0)
  x, y, z = GetUnitPos(0)
  MoveUnit(0, x, y, z)
  WaitMoveUnit(0)
  SetUnitDir(0, dir)
  WaitFade()
  ChangeScript("/script/event/evt_0408.lbn")
  return
end
