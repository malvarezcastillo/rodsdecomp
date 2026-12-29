ChangeMapDefaultPos(47, 0, 0)
if CheckGameFlag(417) == true then
  ChangeScript("/script/sub00/sub_0004c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0004e.lbn")
  return
end
