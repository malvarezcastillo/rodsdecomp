ChangeMapDefaultPos(4, 5, 0)
if CheckGameFlag(554) == true then
  ChangeScript("/script/sub01/sub_0030h.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0030b.lbn")
  return
end
