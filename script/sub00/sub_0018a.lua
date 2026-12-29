ChangeMapDefaultPos(48, 0, 0)
if CheckGameFlag(529) == true and CheckGameFlag(532) == true then
  ChangeScript("/script/sub00/sub_0018c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0018h.lbn")
  return
end
