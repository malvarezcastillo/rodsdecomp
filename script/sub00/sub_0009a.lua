ChangeMapDefaultPos(0, 4, 0)
if CheckGameFlag(473) == true then
  ChangeScript("/script/sub00/sub_0009p.lbn")
  return
elseif CheckGameFlag(927) == true then
  ChangeScript("/script/sub00/sub_0009c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0009e.lbn")
  return
end
