ChangeMapDefaultPos(1, 2, 0)
if CheckGameFlag(788) == true then
  ChangeScript("/script/sub01/sub_0038c.lbn")
  return
else
  ChangeScript("/script/sub01/sub_0038e.lbn")
  return
end
