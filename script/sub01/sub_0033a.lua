ChangeMapDefaultPos(3, 0, 0)
if CheckGameFlag(721) == true and CheckGameFlag(934) == true then
  ChangeScript("/script/sub01/sub_0033c.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0033e.lbn")
  return
end
