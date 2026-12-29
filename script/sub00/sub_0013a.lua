ChangeMapDefaultPos(1, 6, 0)
if CheckGameFlag(509) == true then
  ChangeScript("/script/sub00/sub_0013d.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0013f.lbn")
  return
end
