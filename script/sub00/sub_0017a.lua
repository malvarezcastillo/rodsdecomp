ChangeMapDefaultPos(3, 2, 0)
if CheckGameFlag(526) == true then
  ChangeScript("/script/sub00/sub_0017c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0017f.lbn")
  return
end
