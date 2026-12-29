if CheckGameFlag(315) == false then
  OnGameFlag(315)
else
  Fadeout(true, true, 0, 60)
  WaitFade()
  ChangeScript("/script/event/evt_0612.lbn")
  return
end
