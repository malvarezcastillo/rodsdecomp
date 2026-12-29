local local1 = {}
LoadMesData("s0109d.msg")
local1.OSUKAL = SearchUnitID(20, 81)
RegistTalkInfoL("オスカル ", "Oscar　", "Oscar　", local1.OSUKAL)
if GetQuestID() ~= -1 and GetQuestID() ~= 109 then
  SetMes(4)
  WaitTime(0.5)
elseif CheckGameFlag(421) == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(1)
    WaitTime(0.5)
    OnGameFlag(421)
    SetQuestID(109)
    SetQuestTown(5)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(421)
    OnGameFlag(423)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
else
  SetBranch(0)
  SetMes(3)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(423) == false then
      SetMes(1)
      WaitTime(0.5)
    else
      SetMes(1)
      WaitTime(0.5)
    end
    SetQuestID(109)
    SetQuestTown(5)
    OnGameFlag(421)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(421)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
