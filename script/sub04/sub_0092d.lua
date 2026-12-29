local local1 = {}
local local2, local3, local4
LoadMesData("s0092d.msg")
local1.MAGICIAN = SearchUnitID(20, 13)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("黒い魔法使い", "Dark Magician　", "Dark Magician　", local1.MAGICIAN)
if GetQuestID() == 92 and CheckGameFlag(667) == true and (20 > GetJobLevel(0) or GetJob(0) ~= 16) then
  SetMes(6)
  WaitTime(0.5)
  OffGameFlag(667)
  OnGameFlag(669)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 92 then
  SetMes(5)
  WaitTime(0.5)
elseif CheckGameFlag(667) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(667)
    OnGameFlag(669)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(667)
    SetQuestID(92)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(669) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    OnGameFlag(667)
    SetQuestID(92)
    SetQuestTown(5)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(667)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
