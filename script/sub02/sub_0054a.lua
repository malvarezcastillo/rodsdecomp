if CheckGameFlag(1005) == true then
  ChangeScript("/script/sub02/sub_0054b.lbn")
  return
elseif CheckGameFlag(1008) == true and SearchPartyMember(3) == false then
  ChangeScript("/script/sub02/sub_0054d.lbn")
  return
elseif CheckGameFlag(1008) == true and SearchPartyMember(3) == true then
  ChangeScript("/script/sub02/sub_0054c.lbn")
  return
elseif CheckGameFlag(1003) == true then
  ChangeScript("/script/sub02/sub_0054d.lbn")
  return
elseif CheckGameFlag(1007) == true and SearchPartyMember(3) == true then
  ChangeScript("/script/sub02/sub_0054e.lbn")
  return
elseif CheckGameFlag(1007) == false then
  ChangeScript("/script/sub02/sub_0054f.lbn")
  return
end
