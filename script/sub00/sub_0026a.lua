ChangeMapDefaultPos(4, 3, 0)
if CheckGameFlag(565) == true and CheckGameFlag(563) == true and CheckGameFlag(564) == true then
  ChangeScript("/script/sub00/sub_0026b.lbn")
  return
elseif CheckGameFlag(565) == true then
  ChangeScript("/script/sub00/sub_0026d.lbn")
  return
elseif CheckGameFlag(563) == true and CheckGameFlag(564) == true then
  ChangeScript("/script/sub00/sub_0026c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0026e.lbn")
  return
end
