local local1 = {}
LoadMesData("s0110d.msg")
local1.LEICHEL = SearchUnitID(20, 85)
RegistTalkInfoL("レイチェル ", "Rachel　", "Rachel　", local1.LEICHEL)
if GetQuestID() ~= -1 and GetQuestID() ~= 110 then
  SetMes(4)
  WaitTime(0.5)
elseif CheckGameFlag(436) == true then
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OnGameFlag(436)
    SetQuestID(110)
    SetQuestTown(5)
  else
    SetMes(1)
    WaitTime(0.5)
    OffGameFlag(436)
    OnGameFlag(437)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
else
  SetBranch(0)
  SetMes(3)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(437) == false then
      SetMes(2)
      WaitTime(0.5)
    else
      SetMes(2)
      WaitTime(0.5)
    end
    SetQuestID(110)
    SetQuestTown(5)
    OnGameFlag(436)
  else
    SetMes(1)
    WaitTime(0.5)
    OffGameFlag(436)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
