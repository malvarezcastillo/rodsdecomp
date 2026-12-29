if CheckGameFlag(0) == false then
  OnGameFlag(0)
elseif CheckGameFlag(1) == false then
  OnGameFlag(1)
else
  SetGameProgress(105)
  Fadeout(true, true, 0, 30)
  WaitFade()
  ChangeScript("/script/event/evt_0105.lbn")
  return
end
