if GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1636) == false and SearchPartyMember(2) == true then
  ChangeScript("/script/sub02/sub_0062e.lbn")
  return
elseif GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1638) == true and CheckGameFlag(1642) == false and SearchPartyMember(2) == true and SearchPartyMember(1) == true then
  ChangeScript("/script/sub04/sub_0096e.lbn")
  return
end
local local1 = 0
local local2 = 0
if GetGuildJobLevel(2) >= 30 and GetGuildJob(2) == 1 then
  local1 = 3
end
local local3 = {}
LoadMesData("mes_rucify.msg")
if SearchPartyMember(2) == true then
  local3.CLIANT = SearchUnitID(2)
  SetUnitPos(local3.CLIANT, -0.843, 0.0078, -0.4)
else
  local3.CLIANT = SearchUnitID(2)
end
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local3.CLIANT)
if local1 == 3 and GetQuestID() == -1 then
  SetMes(13)
  WaitTime(0.5)
elseif local1 == 3 and GetQuestID() ~= -1 and GetQuestID() ~= 69 then
  SetMes(14)
  WaitTime(0.5)
elseif GetQuestID() == 69 then
  SetMes(15)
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
elseif GetGameProgress() == 601 then
  SetMes(5)
  WaitTime(0.5)
elseif GetGameProgress() == 602 then
  SetMes(6)
  WaitTime(0.5)
elseif GetGameProgress() == 603 then
  SetMes(7)
  WaitTime(0.5)
elseif GetGameProgress() >= 604 and GetGameProgress() <= 700 then
  SetMes(8)
  WaitTime(0.5)
elseif GetGameProgress() >= 800 and GetGameProgress() <= 803 then
  SetMes(9)
  WaitTime(0.5)
elseif GetGameProgress() >= 900 and GetGameProgress() <= 1300 then
  SetMes(10)
  WaitTime(0.5)
elseif GetGameProgress() >= 1400 then
  SetMes(11)
  WaitTime(0.5)
else
  SetMes(12)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
