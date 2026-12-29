LoadMesData("s0032.msg")
SetBranch(0)
SetMes(14)
WaitTime(0.5)
if GetBranchResult() == 0 then
  SetMes(15)
  WaitTime(0.5)
  OffGameFlag(1927)
  OffGameFlag(342)
  SetMainQuestID(70)
else
  SetMes(17)
  WaitTime(0.5)
  OnGameFlag(1928)
  OnGameFlag(343)
  SetMainQuestID(72)
end
UnloadMesData()
