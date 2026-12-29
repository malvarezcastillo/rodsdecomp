ChangeMapDefaultPos(2, 0, 0)
if CheckGameFlag(470) == true then
  ChangeScript("/script/sub00/sub_0002p.lbn")
  return
elseif CheckGameFlag(407) == true and CheckGameFlag(921) == true then
  ChangeScript("/script/sub00/sub_0002g.lbn")
  return
elseif CheckGameFlag(407) == true then
  ChangeScript("/script/sub00/sub_0002f.lbn")
  return
elseif CheckGameFlag(921) == true then
  ChangeScript("/script/sub00/sub_0002c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0002e.lbn")
  return
end
