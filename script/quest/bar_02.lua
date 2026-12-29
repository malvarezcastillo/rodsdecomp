LoadMesData("msg_bar_master.msg")
SetBranch(0)
SetMes(6)
WaitTime(0.5)
if GetBranchResult() == 0 then
  OnGameFlag(85)
  SetMes(7)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  StartQuestClearDemo()
elseif GetBranchResult() == 1 then
  SetMes(8)
  WaitTime(0.5)
  if GetQuestID() == 1 then
    OffGameFlag(920)
  elseif GetQuestID() == 2 then
    OffGameFlag(921)
  elseif GetQuestID() == 3 then
    OffGameFlag(922)
  elseif GetQuestID() == 3 then
    OffGameFlag(923)
  elseif GetQuestID() == 34 then
    OffGameFlag(924)
  elseif GetQuestID() == 36 then
    OffGameFlag(761)
  elseif GetQuestID() == 6 then
    OffGameFlag(925)
  elseif GetQuestID() == 7 then
    OffGameFlag(926)
  elseif GetQuestID() == 9 then
    OffGameFlag(927)
  elseif GetQuestID() == 47 then
  elseif GetQuestID() == 63 then
  elseif GetQuestID() == 79 then
  elseif GetQuestID() == 11 then
    OffGameFlag(928)
  elseif GetQuestID() == 12 then
    OffGameFlag(929)
  elseif GetQuestID() == 13 then
  elseif GetQuestID() == 14 then
  elseif GetQuestID() == 15 then
    OffGameFlag(930)
  elseif GetQuestID() == 38 then
    OffGameFlag(788)
  elseif GetQuestID() == 16 then
    OffGameFlag(932)
  elseif GetQuestID() == 16 then
    OffGameFlag(933)
  elseif GetQuestID() == 18 then
  elseif GetQuestID() == 19 then
  elseif GetQuestID() == 33 then
    OffGameFlag(934)
  elseif GetQuestID() == 78 then
    OffGameFlag(1594)
  elseif GetQuestID() == 26 then
    OffGameFlag(564)
  elseif GetQuestID() == 27 then
  elseif GetQuestID() == 28 then
  elseif GetQuestID() == 29 then
    OffGameFlag(589)
  elseif GetQuestID() == 30 then
  end
end
UnloadMesData()
