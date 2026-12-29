OffGameFlag(85)
Fadein(true, true, 60)
WaitFade()
LoadMesData("msg_bar_master.msg")
SetMes(9)
WaitTime(0.5)
SetQuestID(-1)
SetQuestTown(-1)
UnloadMesData()
if CheckGameFlag(332) == true then
  ChangeScript("/script/event/famequest_bar_subclear00.lbn")
  return
elseif CheckGameFlag(334) == true then
  ChangeScript("/script/event/famequest_bar_subclear01.lbn")
  return
end
