if SearchPartyMember(4) and SearchPartyMember(1) and CheckGameFlag(1321) == true and CheckGameFlag(1323) == true and GetItemNum(0, 14) >= 5 and GetItemNum(0, 15) >= 2 then
  ChangeScript("/script/sub02/sub_0056e.lbn")
  return
elseif SearchPartyMember(4) and SearchPartyMember(1) and CheckGameFlag(1321) == false then
  ChangeScript("/script/sub02/sub_0056c.lbn")
  return
else
  ChangeScript("/script/sub02/sub_0056d.lbn")
  return
end
