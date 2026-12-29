if SearchPartyMember(2) == true and SearchPartyMember(3) == true and CheckGameFlag(1104) == true then
  ChangeScript("/script/sub02/sub_0058i.lbn")
  return
elseif CheckGameFlag(1101) == true then
  ChangeScript("/script/sub02/sub_0058e.lbn")
  return
elseif SearchPartyMember(2) == true and SearchPartyMember(3) == true and CheckGameFlag(1100) == true and GetQuestID() == -1 then
  ChangeScript("/script/sub02/sub_0058d.lbn")
  return
elseif SearchPartyMember(2) == true and SearchPartyMember(3) == true and GetQuestID() == -1 then
  ChangeScript("/script/sub02/sub_0058b.lbn")
  return
else
  ChangeScript("/script/sub02/sub_0058c.lbn")
  return
end
