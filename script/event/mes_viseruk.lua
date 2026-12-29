if GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1339) == false and SearchPartyMember(3) == true and SearchPartyMember(1) == true then
  ChangeScript("/script/sub04/sub_0098b.lbn")
  return
elseif GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1005) == true and CheckGameFlag(1180) == false and SearchPartyMember(3) == true then
  ChangeScript("/script/sub02/sub_0061a.lbn")
  return
end
local local1 = 0
local local2 = 0
if GetGuildJobLevel(3) >= 30 and GetGuildJob(3) == 5 then
  local1 = 3
end
local local3 = {}
LoadMesData("mes_viseruk.msg")
if SearchPartyMember(3) == true then
  local3.CLIANT = SearchUnitID(3)
  if CheckGameFlag(422) == true then
    SetUnitPos(local3.CLIANT, -0.63, 0.0078, 0.0085)
  else
    SetUnitPos(local3.CLIANT, -0.48, 0.0078, 1.265)
  end
else
  local3.CLIANT = SearchUnitID(3)
end
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local3.CLIANT)
if local1 == 3 and GetQuestID() == -1 then
  SetMes(8)
  WaitTime(0.5)
elseif local1 == 3 and GetQuestID() ~= -1 and GetQuestID() ~= 68 then
  SetMes(9)
  WaitTime(0.5)
elseif GetQuestID() == 68 then
  SetMes(10)
  WaitTime(0.5)
elseif GetGameProgress() == 504 then
  SetMes(0)
  WaitTime(0.5)
elseif GetGameProgress() == 505 then
  SetMes(1)
  WaitTime(0.5)
elseif GetGameProgress() == 506 then
  SetMes(2)
  WaitTime(0.5)
elseif GetGameProgress() == 507 then
  SetMes(3)
  WaitTime(0.5)
elseif GetGameProgress() == 600 then
  SetMes(4)
  WaitTime(0.5)
elseif GetGameProgress() >= 800 and GetGameProgress() <= 803 then
  SetMes(5)
  WaitTime(0.5)
elseif GetGameProgress() >= 1400 and CheckGameFlag(1180) == true and CheckGameFlag(1181) == false then
  SetMes(11)
  WaitTime(0.5)
elseif GetGameProgress() >= 1400 then
  SetMes(6)
  WaitTime(0.5)
else
  SetMes(7)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
