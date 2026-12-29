if CheckGameFlag(1644) == true and CheckGameFlag(1649) == false then
  ChangeScript("/script/sub04/sub_0096q.lbn")
  return
elseif CheckGameFlag(1646) == true and SearchPartyMember(1) == true and SearchPartyMember(2) == true then
  ChangeScript("/script/sub04/sub_0096c.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0096r.lbn")
  return
end
