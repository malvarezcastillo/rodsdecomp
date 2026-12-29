if SearchPartyMember(4) == true and SearchPartyMember(3) == true and CheckGameFlag(1328) == true and CheckGameFlag(1329) == true then
  ChangeScript("/script/sub02/sub_0057c.lbn")
  return
else
  ChangeScript("/script/sub02/sub_0057d.lbn")
  return
end
