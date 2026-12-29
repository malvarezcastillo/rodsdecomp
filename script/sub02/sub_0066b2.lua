local local1 = {}
local local2, local3, local4
local1.SOGUARD = SearchUnitID(20, 12)
RegistTalkInfoL("ソガード ", "Sogard　", "Sogard　", local1.SOGUARD)
LoadMesData("s0066.msg")
SetBranch(0)
SetMes(6)
WaitTime(0.5)
if GetBranchResult() == 0 then
  SetMes(7)
  WaitTime(0.5)
  OnGameFlag(1410)
  OffGameFlag(1411)
  SetQuestID(-1)
  SetQuestTown(-1)
else
  SetMes(8)
  WaitTime(0.5)
end
UnloadMesData()
