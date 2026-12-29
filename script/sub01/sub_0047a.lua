ChangeMapDefaultPos(0, 8, 0)
if CheckGameFlag(951) == true and CheckGameFlag(955) == true then
  ChangeScript("/script/sub01/sub_0047c.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0047e.lbn")
  return
end
