ChangeMapDefaultPos(2, 5, 0)
if CheckGameFlag(402) == true and CheckGameFlag(401) == true and CheckGameFlag(920) == true then
  ChangeScript("/script/sub00/sub_0001b.lbn")
  return
elseif CheckGameFlag(402) == true and CheckGameFlag(401) == false then
  ChangeScript("/script/sub00/sub_0001i.lbn")
  return
elseif CheckGameFlag(920) == true and CheckGameFlag(401) == true then
  ChangeScript("/script/sub00/sub_0001c.lbn")
  return
elseif CheckGameFlag(401) == false then
  ChangeScript("/script/sub00/sub_0001e.lbn")
  return
end
