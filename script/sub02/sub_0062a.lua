if CheckGameFlag(1637) == true and CheckGameFlag(1640) == true and SearchPartyMember(2) == true then
  ChangeScript("/script/sub02/sub_0062c.lbn")
  return
else
  ChangeScript("/script/sub02/sub_0062r.lbn")
  return
end
