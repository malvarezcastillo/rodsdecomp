ChangeMapDefaultPos(0, 4, 0)
if CheckGameFlag(472) == true then
  ChangeScript("/script/sub00/sub_0007p.lbn")
  return
elseif CheckGameFlag(926) == true and CheckGameFlag(431) == true then
  ChangeScript("/script/sub00/sub_0007c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0007e.lbn")
  return
end
