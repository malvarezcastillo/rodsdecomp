ChangeMapDefaultPos(1, 5, 0)
if CheckGameFlag(517) == true and CheckGameFlag(930) == true then
  ChangeScript("/script/sub00/sub_0015b.lbn")
  return
elseif CheckGameFlag(517) == true then
  ChangeScript("/script/sub00/sub_0015g.lbn")
  return
elseif CheckGameFlag(516) == true and CheckGameFlag(930) == true then
  ChangeScript("/script/sub00/sub_0015c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0015e.lbn")
  return
end
