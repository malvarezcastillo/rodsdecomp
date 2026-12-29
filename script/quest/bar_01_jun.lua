LoadMesData("msg_bar_master.msg")
SetMes(0)
WaitTime(0.5)
if GetOrderAble(3) == 1 then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    UnloadMesData()
    SetQuestTown(3)
    StartQuestView(3)
    return
  elseif GetBranchResult() == 1 then
    SetMes(3)
    WaitTime(0.5)
    UnloadMesData()
  end
elseif GetOrderAble(3) == -1 then
  SetMes(2)
  WaitTime(0.5)
  UnloadMesData()
end
