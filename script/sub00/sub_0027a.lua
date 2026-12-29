ChangeMapDefaultPos(4, 3, 0)
if CheckGameFlag(573) == true then
  ChangeScript("/script/sub00/sub_0027c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0027e.lbn")
  return
end
