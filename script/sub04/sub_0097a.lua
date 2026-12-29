if CheckGameFlag(1654) == true and GetItemNum(22, 22) > 0 and SearchPartyMember(1) == true and SearchPartyMember(4) == true then
  ChangeScript("/script/sub04/sub_0097c.lbn")
  return
else
  ChangeScript("/script/sub04/sub_0097r.lbn")
  return
end
