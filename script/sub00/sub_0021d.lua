local local1 = {}
LoadMesData("s0021d.msg")
local1.CLIANT = SearchUnitID(20, 13)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ジャッジ ", "Judge　", "Judge　", local1.CLIANT)
if GetQuestID() == 21 and CheckGameFlag(594) == true and (GetJobLevel(0) < 40 and GetJob(0) == 2 or GetJob(0) ~= 2 and GetJob(0) ~= 9) then
  SetMes(9)
  WaitTime(0.5)
  OffGameFlag(594)
  OffGameFlag(597)
  OffGameFlag(598)
  OffGameFlag(599)
  OnGameFlag(596)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 21 then
  SetMes(8)
  WaitTime(0.5)
elseif CheckGameFlag(594) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(594)
    OffGameFlag(597)
    OffGameFlag(598)
    OffGameFlag(599)
    OnGameFlag(596)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(594)
    SetQuestID(21)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(596) == false then
      SetMes(4)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
    end
    SetQuestID(21)
    SetQuestTown(5)
    OnGameFlag(594)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(594)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
