ChangeMapDefaultPos(1, 4, 0)
if CheckGameFlag(474) == true and CheckGameFlag(559) == true and CheckGameFlag(560) ~= true then
  ChangeScript("/script/sub00/sub_0014p.lbn")
  return
elseif CheckGameFlag(512) == true and CheckGameFlag(559) == true and CheckGameFlag(560) ~= true then
  ChangeScript("/script/sub00/sub_0014g.lbn")
  return
elseif CheckGameFlag(512) == true and CheckGameFlag(559) == true and CheckGameFlag(560) == true then
  ChangeScript("/script/sub00/sub_0014h.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0014b.lbn")
  return
end
