if GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(857) == false and SearchPartyMember(1) == true and SearchPartyMember(2) == true then
  ChangeScript("/script/sub01/sub_0046a.lbn")
  return
elseif GetGameProgress() >= 1400 and GetQuestID() == 46 and CheckGameFlag(857) == false and SearchPartyMember(1) == true and SearchPartyMember(2) == true then
  ChangeScript("/script/sub01/sub_0046a.lbn")
  return
elseif GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1650) == false and SearchPartyMember(1) == true and SearchPartyMember(4) == true then
  ChangeScript("/script/sub04/sub_0097e.lbn")
  return
end
local local1 = 0
local local2 = {}
LoadMesData("mes_heroine.msg")
if SearchPartyMember(1) == true then
  local2.CLIANT = SearchUnitID(1)
  SetUnitPos(local2.CLIANT, 0.13, 0.0078, -0.17)
else
  local2.CLIANT = SearchUnitID(1)
end
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local2.CLIANT)
if GetGameProgress() == 500 and CheckGameFlag(827) == false then
  SetMes(0)
  WaitTime(0.5)
elseif GetGameProgress() == 500 and CheckGameFlag(827) == true then
  SetMes(1)
  WaitTime(0.5)
elseif GetGameProgress() == 501 then
  SetMes(2)
  WaitTime(0.5)
elseif GetGameProgress() == 502 then
  SetMes(3)
  WaitTime(0.5)
elseif GetGameProgress() == 504 then
  SetMes(4)
  WaitTime(0.5)
elseif GetGameProgress() == 505 then
  SetMes(5)
  WaitTime(0.5)
elseif GetGameProgress() == 506 then
  SetMes(6)
  WaitTime(0.5)
elseif GetGameProgress() == 507 then
  SetMes(7)
  WaitTime(0.5)
elseif GetGameProgress() == 600 then
  SetMes(8)
  WaitTime(0.5)
elseif GetGameProgress() >= 1400 then
  SetMes(9)
  WaitTime(0.5)
else
  SetMes(10)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
