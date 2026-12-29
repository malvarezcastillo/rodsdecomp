local local1 = {}
LoadMesData("s0094.msg")
local1.EDO = SearchUnitID(20, 60)
RegistTalkInfoL("エドウィン ", "Edwin　", "Edwin　", local1.EDO)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
if GetQuestID() ~= -1 and GetQuestID() ~= 94 then
  SetMes(52)
  WaitTime(0.5)
elseif CheckGameFlag(1886) == true then
  SetBranch(0)
  SetMes(16)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(48)
    WaitTime(0.5)
    OnGameFlag(1886)
    SetQuestID(94)
    SetQuestTown(5)
  else
    SetMes(49)
    WaitTime(0.5)
    SetMes(50)
    WaitTime(0.5)
    OffGameFlag(1886)
    OnGameFlag(1888)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
else
  SetBranch(0)
  SetMes(51)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1888) == false then
      SetMes(48)
      WaitTime(0.5)
      SetMes(15)
      WaitTime(0.5)
    else
      SetMes(48)
      WaitTime(0.5)
      SetMes(15)
      WaitTime(0.5)
    end
    SetQuestID(94)
    SetQuestTown(5)
    OnGameFlag(1886)
  else
    SetMes(50)
    WaitTime(0.5)
    OffGameFlag(1886)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
