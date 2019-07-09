### "canvasclean" points to the executable from external plotting utility https://gitlab.cern.ch/edreyer/canvascleaner

dir="output/"
basenameFixedWidth="coupling_enu_converted"
basename="coupling_enu_converted_doWidthMatching"

#gTl_gTq plane (legend vertical):
canvasclean ${dir}HVT_${basename}_gTl_gTq_3000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gTq_4000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gTq_5000_lnu_obs.dat
canvasclean ${dir}HVT_${basename}_gTl_gTq_3000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gTq_4000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gTq_5000_lnu_exp.dat

#gTl_gPhi plane (legend horizontal):
canvasclean ${dir}HVT_${basename}_gTl_gPhi_3000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gPhi_4000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gPhi_5000_lnu_obs.dat
canvasclean ${dir}HVT_${basename}_gTl_gPhi_3000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gPhi_4000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gPhi_5000_lnu_exp.dat

#gTl_gTq plane widthMatching comparison:
#canvasclean ${dir}HVT_${basename}_gTl_gTq_3000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gTq_4000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gTq_5000_lnu_obs.dat ${dir}HVT_${basenameFixedWidth}_gTl_gTq_3000_lnu_obs.dat ${dir}HVT_${basenameFixedWidth}_gTl_gTq_4000_lnu_obs.dat ${dir}HVT_${basenameFixedWidth}_gTl_gTq_5000_lnu_obs.dat
#canvasclean ${dir}HVT_${basename}_gTl_gTq_3000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gTq_4000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gTq_5000_lnu_exp.dat ${dir}HVT_${basenameFixedWidth}_gTl_gTq_3000_lnu_exp.dat ${dir}HVT_${basenameFixedWidth}_gTl_gTq_4000_lnu_exp.dat ${dir}HVT_${basenameFixedWidth}_gTl_gTq_5000_lnu_exp.dat

#gTl_gPhi plane widthMatching comparison:
#canvasclean ${dir}HVT_${basename}_gTl_gPhi_3000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gPhi_4000_lnu_obs.dat ${dir}HVT_${basename}_gTl_gPhi_5000_lnu_obs.dat ${dir}HVT_${basenameFixedWidth}_gTl_gPhi_3000_lnu_obs.dat ${dir}HVT_${basenameFixedWidth}_gTl_gPhi_4000_lnu_obs.dat ${dir}HVT_${basenameFixedWidth}_gTl_gPhi_5000_lnu_obs.dat
#canvasclean ${dir}HVT_${basename}_gTl_gPhi_3000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gPhi_4000_lnu_exp.dat ${dir}HVT_${basename}_gTl_gPhi_5000_lnu_exp.dat ${dir}HVT_${basenameFixedWidth}_gTl_gPhi_3000_lnu_exp.dat ${dir}HVT_${basenameFixedWidth}_gTl_gPhi_4000_lnu_exp.dat ${dir}HVT_${basenameFixedWidth}_gTl_gPhi_5000_lnu_exp.dat
