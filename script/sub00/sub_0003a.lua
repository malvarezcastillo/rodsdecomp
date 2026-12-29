ChangeMapDefaultPos(2, 4, 0)
if CheckGameFlag(471) == true then
  ChangeScript("/script/sub00/sub_0003p.lbn")
  return
elseif CheckGameFlag(411) == true and CheckGameFlag(922) == true then
  ChangeScript("/script/sub00/sub_0003c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0003e.lbn")
  return
end
