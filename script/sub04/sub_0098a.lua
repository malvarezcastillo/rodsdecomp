if CheckGameFlag(1342) == true and CheckGameFlag(694) == false then
  ChangeScript("/script/sub04/sub_0098p.lbn")
  return
elseif SearchPartyMember(1) == true and SearchPartyMember(3) == true and CheckGameFlag(1340) == true and CheckGameFlag(1341) == true then
  ChangeScript("/script/sub04/sub_0098c.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0098d.lbn")
  return
end
