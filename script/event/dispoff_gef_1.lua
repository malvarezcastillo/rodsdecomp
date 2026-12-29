DispMapModel(1, false)
if CheckGameFlag(87) == false then
  OnGameFlag(87)
  ChangeScript("/script/event/fieldmap_in.lbn")
  return
end
OnGameFlag(87)
Fadein(true, true)
WaitFade()
