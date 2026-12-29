ChangeMapDefaultPos(3, 1, 0)
if CheckGameFlag(537) == true and CheckGameFlag(540) == true then
  ChangeScript("/script/sub00/sub_0019c.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0019j.lbn")
  return
end
