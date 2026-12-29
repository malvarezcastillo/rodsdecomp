ChangeMapDefaultPos(0, 8, 0)
if CheckGameFlag(1221) == true and CheckGameFlag(1224) == true then
  ChangeScript("/script/sub02/sub_0063c.lbn")
  return
else
  ChangeScript("/script/sub02/sub_0063e.lbn")
  return
end
