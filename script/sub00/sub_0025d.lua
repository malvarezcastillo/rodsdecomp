local local1 = {}
LoadMesData("s0025d.msg")
local1.CLIANT = SearchUnitID(20, 39)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジム ", "Jim　", "Jim　", local1.CLIANT)
if GetQuestID() == 25 and CheckGameFlag(459) == true and (GetJobLevel(0) < 40 and GetJob(0) == 7 or GetJob(0) ~= 7 and GetJob(0) ~= 14) then
  SetMes(8)
  WaitTime(0.5)
  OffGameFlag(459)
  OffGameFlag(462)
  OnGameFlag(461)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 25 then
  SetMes(7)
  WaitTime(0.5)
elseif CheckGameFlag(459) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(459)
    OffGameFlag(462)
    OnGameFlag(461)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(459)
    SetQuestID(25)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(461) == false then
      SetMes(3)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(25)
    SetQuestTown(5)
    OnGameFlag(459)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(459)
    OffGameFlag(462)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
