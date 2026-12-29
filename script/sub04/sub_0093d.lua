local local1 = {}
local local2, local3, local4
LoadMesData("s0093d.msg")
local1.KEY_SHARMAN = SearchUnitID(20, 78)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("不思議な女性", "Mysterious Woman　", "Mysterious Woman　", local1.KEY_SHARMAN)
if GetQuestID() ~= -1 and GetQuestID() ~= 93 then
  SetMes(8)
  WaitTime(0.5)
elseif CheckGameFlag(660) == true and (20 > GetJobLevel(0) or GetJob(0) ~= 15) then
  SetMes(7)
  WaitTime(0.5)
  OffGameFlag(660)
  OnGameFlag(662)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif CheckGameFlag(660) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(660)
    OnGameFlag(662)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(660)
    SetQuestID(93)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(662) == false then
      SetMes(4)
      WaitTime(0.5)
      SetMes(5)
      WaitTime(0.5)
      SetMes(6)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    OnGameFlag(660)
    SetQuestID(93)
    SetQuestTown(5)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(660)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
