ChangeMapDefaultPos(0, 1, 0)
if CheckGameFlag(925) == true and CheckGameFlag(426) == true then
  ChangeScript("/script/sub00/sub_0006c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0006e.lbn")
  return
end
