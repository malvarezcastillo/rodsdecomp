ChangeMapDefaultPos(1, 0, 0)
if CheckGameFlag(501) == true and CheckGameFlag(928) == true then
  SubItem(1, 6, 10)
  ChangeScript("/script/sub00/sub_0011c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0011e.lbn")
  return
end
