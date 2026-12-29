ChangeMapDefaultPos(4, 5, 0)
if CheckGameFlag(581) == true then
  ChangeScript("/script/sub00/sub_0028c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0028e.lbn")
  return
end
