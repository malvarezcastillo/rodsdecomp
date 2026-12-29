local local1 = {}
local local2, local3, local4
if SearchUnitID(20, 12) ~= -1 then
  local1.SOGUARD = SearchUnitID(20, 12)
end
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ソガード ", "Sogard　", "Sogard　", local1.SOGUARD)
LoadMesData("s0066.msg")
if GetQuestID() ~= -1 and GetQuestID() ~= 66 then
  SetMes(45)
  WaitTime(0.5)
else
  SetBranch(0)
  SetMes(5)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(4)
    WaitTime(0.5)
    OnGameFlag(1411)
    SetQuestID(66)
    SetQuestTown(5)
  else
    SetMes(3)
    WaitTime(0.5)
  end
end
UnloadMesData()
ClearTalkInfo()
