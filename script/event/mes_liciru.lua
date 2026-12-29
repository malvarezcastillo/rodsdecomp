if GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1322) == false and SearchPartyMember(4) == true and SearchPartyMember(1) == true then
  ChangeScript("/script/sub02/sub_0056b.lbn")
  return
elseif GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(982) == true and CheckGameFlag(992) == false and SearchPartyMember(4) == true then
  ChangeScript("/script/sub02/sub_0052g.lbn")
  return
elseif CheckGameFlag(1324) == true and CheckGameFlag(690) == false then
  ChangeScript("/script/sub02/sub_0056p.lbn")
  return
end
local local1 = 0
local local2 = 0
if GetGuildJobLevel(4) >= 30 and GetGuildJob(4) == 2 then
  local1 = 3
end
local local3 = {}
LoadMesData("mes_liciru.msg")
if SearchPartyMember(4) == true then
  local3.CLIANT = SearchUnitID(4)
  SetUnitPos(local3.CLIANT, 0.612158, 0.007812, 0.728867)
else
  local3.CLIANT = SearchUnitID(4)
end
RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local3.CLIANT)
if local1 == 3 and GetQuestID() == -1 then
  if GetGameProgress() >= 601 and GetGameProgress() < 700 then
    SetUnitPos(local3.CLIANT, 0.44, 0.007812, 0.89)
    SetMes(17)
  else
    SetMes(17)
  end
  WaitTime(0.5)
elseif local1 == 3 and GetQuestID() ~= -1 and GetQuestID() ~= 67 then
  if GetGameProgress() >= 601 and GetGameProgress() < 700 then
    SetUnitPos(local3.CLIANT, 0.44, 0.007812, 0.89)
    SetMes(18)
  else
    SetMes(18)
  end
  WaitTime(0.5)
elseif GetQuestID() == 67 then
  if GetGameProgress() >= 601 and GetGameProgress() < 700 then
    SetUnitPos(local3.CLIANT, 0.44, 0.007812, 0.89)
    SetMes(19)
  else
    SetMes(19)
  end
  WaitTime(0.5)
elseif GetGameProgress() == 500 and CheckGameFlag(827) == false then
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
elseif GetGameProgress() == 601 then
  SetUnitPos(local3.CLIANT, 0.44, 0.007812, 0.89)
  SetMes(9)
  WaitTime(0.5)
elseif GetGameProgress() == 602 then
  SetUnitPos(local3.CLIANT, 0.44, 0.007812, 0.89)
  SetMes(10)
  WaitTime(0.5)
elseif GetGameProgress() == 603 then
  SetUnitPos(local3.CLIANT, 0.44, 0.007812, 0.89)
  SetMes(11)
  WaitTime(0.5)
elseif GetGameProgress() >= 604 and GetGameProgress() <= 700 then
  SetUnitPos(local3.CLIANT, 0.44, 0.007812, 0.89)
  SetMes(12)
  WaitTime(0.5)
elseif GetGameProgress() >= 800 and GetGameProgress() <= 803 then
  SetMes(13)
  WaitTime(0.5)
elseif GetGameProgress() >= 900 and GetGameProgress() <= 1300 then
  SetMes(14)
  WaitTime(0.5)
elseif GetGameProgress() >= 1400 then
  SetMes(15)
  WaitTime(0.5)
else
  SetMes(16)
  WaitTime(0.5)
end
ClearTalkInfo()
UnloadMesData()
