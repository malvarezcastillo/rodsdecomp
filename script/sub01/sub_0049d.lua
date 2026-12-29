local local1 = {}
LoadMesData("s0049d.msg")
local1.CLIANT = SearchUnitID(20, 24)
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("アーシェル ", "Ashley　", "Ashley　", local1.CLIANT)
if GetQuestID() == 49 and CheckGameFlag(959) == true and (20 > GetJobLevel(0) and GetJob(0) == 4 or GetJob(0) ~= 4 and GetJob(0) ~= 11) then
  SetMes(25)
  WaitTime(0.5)
  OffGameFlag(959)
  OnGameFlag(961)
  SetQuestID(-1)
  SetQuestTown(-1)
elseif GetQuestID() ~= -1 and GetQuestID() ~= 49 then
  SetMes(24)
  WaitTime(0.5)
elseif CheckGameFlag(959) == true then
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(959)
    OnGameFlag(961)
    SetQuestID(-1)
    SetQuestTown(-1)
  else
    SetMes(3)
    WaitTime(0.5)
    SetMes(26)
    WaitTime(0.5)
    OnGameFlag(959)
    SetQuestID(49)
    SetQuestTown(5)
  end
else
  SetBranch(0)
  SetMes(0)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if CheckGameFlag(961) == false then
      SetMes(3)
      WaitTime(0.5)
      SetMes(26)
      WaitTime(0.5)
    else
      SetMes(3)
      WaitTime(0.5)
      SetMes(26)
      WaitTime(0.5)
    end
    OnGameFlag(959)
    SetQuestID(49)
    SetQuestTown(5)
  else
    SetMes(2)
    WaitTime(0.5)
    OffGameFlag(959)
    SetQuestID(-1)
    SetQuestTown(-1)
  end
end
ClearTalkInfo()
UnloadMesData()
