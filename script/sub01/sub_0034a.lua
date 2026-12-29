ChangeMapDefaultPos(2, 1, 0)
if CheckGameFlag(731) == true and CheckGameFlag(924) == true then
  ChangeScript("/script/sub01/sub_0034c.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0034e.lbn")
  return
end
