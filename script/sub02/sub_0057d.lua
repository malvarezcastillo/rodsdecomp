local local1 = {}
LoadMesData("s0057d.msg")
local1.SYOUNIN = SearchUnitID(UNIT_NPC_1_M_03)
if GetQuestID() ~= -1 and GetQuestID() ~= 57 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(1328) == true and CheckGameFlag(1329) == false then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1328)
    OnGameFlag(1331)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(1328)
    SetQuestID(57)
    SetQuestTown(5)
  end
elseif SearchPartyMember(4) == true and SearchPartyMember(3) == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(1331) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(4)
      WaitTime(0.5)
    end
    SetQuestID(57)
    SetQuestTown(5)
    OnGameFlag(1328)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(1328)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
else
  SetMes(6)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
