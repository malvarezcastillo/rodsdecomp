local local1 = {}
LoadMesData("s0041d.msg")
local1.CLIANT = SearchUnitID(20, 13)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("マローネ ", "Malone　", "Malone　", local1.CLIANT)
if GetQuestID() == 41 and CheckGameFlag(799) == true and (20 > GetJobLevel(0) and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  SetMes(9)
  WaitTime(0.5)
  OffGameFlag(799)
  OnGameFlag(801)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 41 then
  SetMes(8)
  WaitTime(0.5)
elseif CheckGameFlag(799) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(799)
    OnGameFlag(801)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(799)
    SetQuestID(41)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(801) == false then
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
      SetMes(6)
      WaitTime(0.5)
      SetMes(7)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(41)
    SetQuestTown(5)
    OnGameFlag(799)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(799)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
