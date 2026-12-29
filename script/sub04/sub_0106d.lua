local local1 = {}
LoadMesData("s0106d.msg")
local1.SOGUARD = SearchUnitID(20, 12)
RegistTalkInfoL("ソガード ", "Sogard　", "Sogard　", local1.SOGUARD)
if GetQuestID() ~= -1 and GetQuestID() ~= 106 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(653) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(653)
    OnGameFlag(655)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(653)
    SetQuestID(106)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(655) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(106)
    SetQuestTown(5)
    OnGameFlag(653)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(653)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
