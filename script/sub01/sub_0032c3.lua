LoadMesData("s0032.msg")
SetBranch(0)
SetMes(6)
WaitTime(0.5)
if GetBranchResult() == 0 then
  SetMes(8)
  WaitTime(0.5)
  OnGameFlag(1926)
else
  SetMes(7)
  WaitTime(0.5)
end
UnloadMesData()
