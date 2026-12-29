if CheckGameFlag(309) == false then
  OnGameFlag(309)
elseif CheckGameFlag(310) == false then
  OnGameFlag(310)
elseif CheckGameFlag(311) == false then
  OnGameFlag(311)
else
  Fadeout(true, true, 0, 60)
  WaitFade()
  ChangeScript("/script/event/evt_0606.lbn")
  return
end
