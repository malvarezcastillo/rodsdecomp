ChangeMapDefaultPos(3, 1, 0)
if CheckGameFlag(932) == true then
  ChangeScript("/script/sub00/sub_0016c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0016g.lbn")
  return
end
