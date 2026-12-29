if CheckGameFlag(326) == false then
  OnGameFlag(326)
else
  OnGameFlag(326)
  Fadeout(true, true, 0, 30)
  WaitFade()
  ChangeScript("/script/event/tut_103.lbn")
  return
end
