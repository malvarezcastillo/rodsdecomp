LoadMesData("msg_bar_master.msg")
SetBranch(0)
SetMes(21)
WaitTime(0.5)
if GetBranchResult() == 0 then
  if GetQuestID() == 2 and CheckItemAdd(0, 15, 1) == 0 or GetQuestID() == 3 and CheckItemAdd(3, 3, 1) == 0 or GetQuestID() == 7 and CheckItemAdd(4, 23, 1) == 0 or GetQuestID() == 9 and CheckItemAdd(11, 18, 1) == 0 or GetQuestID() == 14 and CheckItemAdd(14, 43, 1) == 0 or GetQuestID() == 36 and CheckItemAdd(1, 20, 1) == 0 or GetQuestID() == 79 and CheckItemAdd(10, 75, 1) == 0 or GetQuestID() == 88 and CheckItemAdd(0, 16, 3) == 0 then
    SetMes(22)
    WaitTime(0.5)
    Fadeout(true, true, 0, 60)
    WaitFade()
    StartQuestClearDemo()
  else
    SetMes(23)
    WaitTime(0.5)
  end
elseif GetBranchResult() == 1 then
  SetMes(8)
  WaitTime(0.5)
end
UnloadMesData()
