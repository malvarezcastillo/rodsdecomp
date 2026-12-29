OnGameFlag(84)
BreakUnitEquipment(1, 2)
GuildMenu(3)
ChangeMap(5, 0, 0)
if CheckGameFlag(1437) == true and GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(845) == true and CheckGameFlag(1334) == false and SearchPartyMember(2) == true then
  ChangeScript("/script/sub02/sub_0064b.lbn")
  return
elseif CheckGameFlag(1429) == true and GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1007) == false and SearchPartyMember(3) == true then
  ChangeScript("/script/sub02/sub_0054g.lbn")
  return
elseif CheckGameFlag(1422) == true and GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(984) == false and SearchPartyMember(4) == true then
  ChangeScript("/script/sub02/sub_0051g.lbn")
  return
elseif GetGameProgress() >= 1400 and GetQuestID() == -1 and CheckGameFlag(1327) == false and SearchPartyMember(4) == true and SearchPartyMember(3) == true then
  ChangeScript("/script/sub02/sub_0057b.lbn")
  return
else
  Fadein(true, true, 30)
end
