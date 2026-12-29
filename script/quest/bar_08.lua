LoadMesData("msg_bar_master.msg")
if GetQuestTown() == 0 then
  SetMes(14)
  WaitTime(0.5)
elseif GetQuestTown() == 1 then
  SetMes(15)
  WaitTime(0.5)
elseif GetQuestTown() == 2 then
  SetMes(16)
  WaitTime(0.5)
elseif GetQuestTown() == 3 then
  SetMes(17)
  WaitTime(0.5)
elseif GetQuestTown() == 4 then
  SetMes(18)
  WaitTime(0.5)
end
UnloadMesData()
if GetQuestID() == 1 then
  OffGameFlag(920)
elseif GetQuestID() == 2 then
  OffGameFlag(921)
elseif GetQuestID() == 3 then
  OffGameFlag(922)
elseif GetQuestID() == 4 then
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
  OffGameFlag(932)
elseif GetQuestID() == 16 then
  OffGameFlag(932)
elseif GetQuestID() == 17 then
  OffGameFlag(933)
elseif GetQuestID() == 18 then
elseif GetQuestID() == 19 then
elseif GetQuestID() == 33 then
  OffGameFlag(934)
elseif GetQuestID() == 78 then
  OffGameFlag(1594)
elseif GetQuestID() == 26 then
  OffGameFlag(564)
elseif GetQuestID() == 26 then
  OffGameFlag(564)
elseif GetQuestID() == 26 then
  OffGameFlag(564)
elseif GetQuestID() == 27 then
elseif GetQuestID() == 28 then
elseif GetQuestID() == 29 then
  OffGameFlag(589)
elseif GetQuestID() == 30 then
end
