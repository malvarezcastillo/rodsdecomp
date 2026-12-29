ChangeMapDefaultPos(1, 1, 0)
if CheckGameFlag(504) == true and CheckGameFlag(929) == true then
  ChangeScript("/script/sub00/sub_0012c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0012e.lbn")
  return
end
